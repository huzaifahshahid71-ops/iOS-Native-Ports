#include "engine/system/_ps2/dot.h"
#include "openblood/replaceable.h"
#include "engine/fysix/particle.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/sysinterface.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/reftab.h"
#include "engine/fysix/fysix_collision.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsextend/waterbox.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/fysix/ragdoll.h"
#include "engine/shared/v3copy.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

ZWaterBoxManager *ConstrainedParticleSystem::m_pWaterBoxManager = 0;

int g_lGravity = 1500;
M33 t[8];
float alphax[8];
float alphay[8];
bool bTransformsInited = false;

static const int g_lSausageA[15] = { 5, 5, 5, 6, 6, 8, 9, 12, 13, 2, 3, 4, 7, 2, 3 };
static const int g_lSausageB[15] = { 6, 8, 2, 9, 3, 12, 13, 14, 15, 4, 7, 10, 11, 1, 1 };
static const float g_lSausageRadius[15] = { 13.0f, 13.0f, 10.0f, 13.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 5.0f, 5.0f, 4.0f, 4.0f, 10.0f, 10.0f };

// 0x00240a3c: Particle::Particle (216 bytes)
Particle::Particle() {
    x[0] = g_pSysInterface->FRand1(0, 0);
    x[1] = g_pSysInterface->FRand1(0, 0);
    x[2] = g_pSysInterface->FRand1(0, 0);
    vcopy(ok_x, x);
    vcopy(oldx, x);
    vset(v, 0.0f, 0.0f, 0.0f);
    mass = 1.0f;
}

// 0x00240b14: Particle::Init (92 bytes)
void Particle::Init(const float *x0, const float *v0, float mass0) {
    vcopy(x, x0);
    vcopy(oldx, x0);
    vcopy(v, v0);
    mass = mass0;
}

// 0x00240b70: ParticleConstraint::ParticleConstraint (16 bytes)
ParticleConstraint::ParticleConstraint() {
    m_pPar1 = 0;
    m_pPar2 = 0;
    m_fDist = 0.0f;
}

// 0x00240b80: ParticleConstraint::Init (16 bytes)
void ParticleConstraint::Init(Particle &par1, Particle &par2, float dist) {
    m_pPar1 = &par1;
    m_pPar2 = &par2;
    m_fDist = dist;
}

// 0x00240b90: ParticleConstraint::Init (28 bytes)
void ParticleConstraint::Init(Particle &par1, Particle &par2) {
    m_pPar1 = &par1;
    m_pPar2 = &par2;
    ComputeDistance();
}

// 0x00240bac: ParticleConstraint::ComputeDistance (108 bytes)
void ParticleConstraint::ComputeDistance() {
    V3 d;
    vsub(d, m_pPar1->x, m_pPar2->x);
    m_fDist = vlen(d);
}

// 0x00240c18: ConstrainedParticleSystem::SetParticlePos (48 bytes)
void ConstrainedParticleSystem::SetParticlePos(int i, const float *pos) {
    vcopy(m_pParticles[i].x, pos);
}

// 0x00240c48: ConstrainedParticleSystem::GetParticleOKPos (44 bytes)
void ConstrainedParticleSystem::GetParticleOKPos(int i, float *pos) const {
    vcopy(pos, m_pParticles[i].ok_x);
}

// 0x00240c74: ConstrainedParticleSystem::SetParticleOKPos (44 bytes)
void ConstrainedParticleSystem::SetParticleOKPos(int i, const float *ok_x) {
    vcopy(m_pParticles[i].ok_x, ok_x);
}

// 0x00240ca0: ConstrainedParticleSystem::LoadSave (100 bytes)
void ConstrainedParticleSystem::LoadSave(ISerializerStream &stream, const bool isSaving) {
    LoadSaveParticles(stream, isSaving);
    LoadSaveConstraints(stream, isSaving);
    stream.Exchange("m_fDamping", m_fDamping);
}

// 0x00240d04: ConstrainedParticleSystem::LoadSaveParticles (220 bytes)
void ConstrainedParticleSystem::LoadSaveParticles(ISerializerStream &stream, const bool isSaving) {
    stream.Exchange("m_iNumParticles", m_iNumParticles);
    Particle *particle = m_pParticles;
    for (int i = 0; i < m_iNumParticles; i++) {
        stream.ExchangeArray("x", particle->x, 3);
        stream.ExchangeArray("ok_x", particle->ok_x, 3);
        stream.ExchangeArray("oldx", particle->oldx, 3);
        stream.ExchangeArray("v", particle->v, 3);
        particle++;
    }
}

// 0x00240de0: ConstrainedParticleSystem::LoadSaveConstraints (492 bytes)
void ConstrainedParticleSystem::LoadSaveConstraints(ISerializerStream &stream, const bool isSaving) {
    stream.Exchange("m_iNumConstraints", m_iNumConstraints);
    ParticleConstraint *constraint = m_pConstraints;
    for (int i = 0; i < m_iNumConstraints; i++) {
        int ix1 = constraint->m_pPar1 - m_pParticles;
        int ix2 = constraint->m_pPar2 - m_pParticles;
        stream.Exchange("ix1", ix1);
        stream.Exchange("ix2", ix2);
        constraint->m_pPar1 = &m_pParticles[ix1];
        constraint->m_pPar2 = &m_pParticles[ix2];
        stream.Exchange("m_fDist", constraint->m_fDist);
        constraint++;
    }
    stream.Exchange("m_iNumSpecialConstraints", m_iNumSpecialConstraints);
    constraint = m_pSpecialConstraints;
    for (int i = 0; i < m_iNumSpecialConstraints; i++) {
        int ix1 = constraint->m_pPar1 - m_pParticles;
        int ix2 = constraint->m_pPar2 - m_pParticles;
        stream.Exchange("ix1", ix1);
        stream.Exchange("ix2", ix2);
        constraint->m_pPar1 = &m_pParticles[ix1];
        constraint->m_pPar2 = &m_pParticles[ix2];
        stream.Exchange("m_fDist", constraint->m_fDist);
        constraint++;
    }
}

// 0x00240fcc: ConstrainedParticleSystem::InitOkX (64 bytes)
void ConstrainedParticleSystem::InitOkX() {
    CopyPositionsToOkPositions();
}

// 0x0024100c: ConstrainedParticleSystem::SetParticleOldPos (48 bytes)
void ConstrainedParticleSystem::SetParticleOldPos(int i, const float *oldpos) {
    vcopy(m_pParticles[i].oldx, oldpos);
}

// 0x0024103c: ConstrainedParticleSystem::GetParticleVel (48 bytes)
void ConstrainedParticleSystem::GetParticleVel(int i, float *vel) const {
    vcopy(vel, m_pParticles[i].v);
}

// 0x0024106c: ConstrainedParticleSystem::GetParticlePos (48 bytes)
void ConstrainedParticleSystem::GetParticlePos(int i, float *pos) const {
    vcopy(pos, m_pParticles[i].x);
}

// 0x0024109c: ConstrainedParticleSystem::GetParticleValues (84 bytes)
void ConstrainedParticleSystem::GetParticleValues(int i, float *pos, float *v, float &mass) const {
    vcopy(pos, m_pParticles[i].x);
    vcopy(v, m_pParticles[i].v);
    mass = m_pParticles[i].mass;
}

// 0x002410f0: ConstrainedParticleSystem::GetParticleOldPos (48 bytes)
void ConstrainedParticleSystem::GetParticleOldPos(int i, float *oldpos) const {
    vcopy(oldpos, m_pParticles[i].oldx);
}

// 0x00241120: ConstrainedParticleSystem::GetParticleValues (112 bytes)
void ConstrainedParticleSystem::GetParticleValues(int i, float *pos, float *v, float &mass, float *oldpos) const {
    vcopy(pos, m_pParticles[i].x);
    vcopy(v, m_pParticles[i].v);
    mass = m_pParticles[i].mass;
    vcopy(oldpos, m_pParticles[i].oldx);
}

// 0x00241190: ConstrainedParticleSystem::SetParticleValues (108 bytes)
void ConstrainedParticleSystem::SetParticleValues(int i, const float *pos, const float *v, float mass, const float *oldpos) {
    vcopy(m_pParticles[i].x, pos);
    vcopy(m_pParticles[i].v, v);
    m_pParticles[i].mass = mass;
    vcopy(m_pParticles[i].oldx, oldpos);
}

// 0x002411fc: ConstrainedParticleSystem::SetParticleVel (48 bytes)
void ConstrainedParticleSystem::SetParticleVel(int i, const float *vel) {
    vcopy(m_pParticles[i].v, vel);
}

// 0x0024122c: ConstrainedParticleSystem::InitConstraint (92 bytes)
void ConstrainedParticleSystem::InitConstraint(int i, int ix1, int ix2) {
    if (i >= 0 && i < m_iNumConstraints)
        m_pConstraints[i].Init(m_pParticles[ix1], m_pParticles[ix2]);
}

// 0x00241288: ConstrainedParticleSystem::InitSpecialConstraint (92 bytes)
void ConstrainedParticleSystem::InitSpecialConstraint(int i, int ix1, int ix2, float fDist) {
    if (i >= 0 && i < m_iNumSpecialConstraints)
        m_pSpecialConstraints[i].Init(m_pParticles[ix1], m_pParticles[ix2], fDist);
}

// 0x002412e4: ConstrainedParticleSystem::InitParticle (72 bytes)
void ConstrainedParticleSystem::InitParticle(int i, float *x, float *v, float mass) {
    if (i < m_iNumParticles)
        m_pParticles[i].Init(x, v, mass);
}

// 0x0024132c: ConstrainedParticleSystem::ComputeDistances (940 bytes)
void ConstrainedParticleSystem::ComputeDistances() {
    ParticleConstraint *pCur = m_pConstraints;
    for (int i = 0; i < m_iNumConstraints; i++) {
        pCur->ComputeDistance();
        pCur++;
    }

    float fDist = (GetDistance(2, 8) + GetDistance(3, 9)) * 0.5f;
    m_pSpecialConstraints[0].Init(m_pParticles[2], m_pParticles[8], fDist * 0.95f);
    m_pSpecialConstraints[1].Init(m_pParticles[3], m_pParticles[9], fDist * 0.95f);

    fDist = GetDistance(5, 9);
    m_pSpecialConstraints[2].Init(m_pParticles[5], m_pParticles[11], fDist * 1.5f);
    fDist = GetDistance(6, 8);
    m_pSpecialConstraints[3].Init(m_pParticles[6], m_pParticles[10], fDist * 1.5f);

    fDist = GetDistance(2, 6);
    m_pSpecialConstraints[4].Init(m_pParticles[2], m_pParticles[11], fDist);
    fDist = GetDistance(3, 5);
    m_pSpecialConstraints[5].Init(m_pParticles[3], m_pParticles[10], fDist);

    fDist = GetDistance(8, 14);
    m_pSpecialConstraints[6].Init(m_pParticles[8], m_pParticles[14], fDist * 0.1f);
    fDist = GetDistance(9, 15);
    m_pSpecialConstraints[7].Init(m_pParticles[9], m_pParticles[15], fDist * 0.1f);

    fDist = GetDistance(8, 12);
    m_pSpecialConstraints[8].Init(m_pParticles[8], m_pParticles[15], fDist);
    m_pSpecialConstraints[9].Init(m_pParticles[2], m_pParticles[15], fDist * 2.0f);

    fDist = GetDistance(9, 13);
    m_pSpecialConstraints[10].Init(m_pParticles[9], m_pParticles[14], fDist);
    m_pSpecialConstraints[11].Init(m_pParticles[3], m_pParticles[14], fDist * 2.0f);

    fDist = GetDistance(2, 10);
    m_pSpecialConstraints[12].Init(m_pParticles[2], m_pParticles[10], -fDist);
    fDist = GetDistance(3, 11);
    m_pSpecialConstraints[13].Init(m_pParticles[3], m_pParticles[11], -fDist);

    if (g_pSysInterface->FRand(0, 0) < 0.5f) {
        fDist = GetDistance(3, 15);
        m_pSpecialConstraints[14].Init(m_pParticles[3], m_pParticles[15], fDist * 0.8f);
    } else {
        fDist = GetDistance(2, 14);
        m_pSpecialConstraints[14].Init(m_pParticles[2], m_pParticles[14], fDist * 0.8f);
    }

    SetNumSpecConstraints(15);
}

// 0x002416d8: ConstrainedParticleSystem::BlowBomb (356 bytes)
void ConstrainedParticleSystem::BlowBomb(const float *pos, float fForce0) {
    if (fForce0 < 0.001f)
        return;
    fForce0 *= 500.0f;
    Particle *particle = m_pParticles;
    for (int i = 0; i < m_iNumParticles; i++) {
        V3 push;
        vsub(push, particle->x, pos);
        vscalar(push, fForce0 / ZMAX(vlen2(push), 100.0f));
        vadd(particle->v, particle->v, push);
        vsub(particle->oldx, particle->oldx, push);
        particle++;
    }
}

// 0x0024183c: ConstrainedParticleSystem::BlowDirBomb (424 bytes)
void ConstrainedParticleSystem::BlowDirBomb(const float *pos, float fForce0, const float *vDir0) {
    V3 vDir;
    vcopy(vDir, vDir0);
    float fForce = fForce0;
    if (fForce < 0.001f)
        return;
    float fLenDir = vlen(vDir);
    if (fLenDir < 0.0001f) {
        BlowBomb(pos, fForce);
        return;
    }
    vscalar(vDir, 1.0f / fLenDir);
    fForce = fForce * 500.0f;
    float sum = 0.0f;
    Particle *p = m_pParticles;
    int i;
    for (i = 0; i < m_iNumParticles; i++) {
        sum += 1.0f / (vdist(p->x, pos) + 1.0f);
        p++;
    }
    p = m_pParticles;
    for (i = 0; i < m_iNumParticles; i++) {
        const float dist = vdist(p->x, pos);
        vaddscalar(p->v, vDir, fForce / ((dist + 1.0f) * sum));
        p++;
    }
}

// 0x002419e4: ConstrainedParticleSystem::ConstrainedParticleSystem (420 bytes)
ConstrainedParticleSystem::ConstrainedParticleSystem(int iType, int nMaxNumParticles) {
    m_bReallyInWater = false;
    m_bReallyInWaterOld = false;
    m_bInWater = false;
    m_fPrevTimeStep = -1.0f;
    m_pFastBox = 0;
    m_pParticles = 0;
    m_pConstraints = 0;
    m_pSpecialConstraints = 0;
    m_iNumSpecialConstraints = 0;
    m_fDamping = 0.01f;
    m_iNumConstraints = 0;
    m_iNumParticles = 0;
    if (nMaxNumParticles) {
        m_iNumParticles = nMaxNumParticles;
        m_pParticles = new Particle[nMaxNumParticles];
        m_iNumConstraints = m_iNumParticles * 4;
        m_pConstraints = new ParticleConstraint[m_iNumConstraints];
        m_iNumSpecialConstraints = 150;
        m_pSpecialConstraints = new ParticleConstraint[150];
        if (iType == 3)
            m_bFollow = false;
        CopyPositionsToOkPositions();
        m_pLnkObj = 0;
    }
}

// 0x00241b88: ConstrainedParticleSystem::SetNumConstraints (8 bytes)
void ConstrainedParticleSystem::SetNumConstraints(int n) { m_iNumConstraints = n; }

// 0x00241b90: ConstrainedParticleSystem::SetNumSpecConstraints (8 bytes)
void ConstrainedParticleSystem::SetNumSpecConstraints(int n) { m_iNumSpecialConstraints = n; }

// 0x00241b98: ConstrainedParticleSystem::SetNumParticles (8 bytes)
void ConstrainedParticleSystem::SetNumParticles(int n, bool bCritical) { m_iNumParticles = n; }

// 0x00241ba0: ConstrainedParticleSystem::ConstrainedParticleSystem (32 bytes)
ConstrainedParticleSystem::ConstrainedParticleSystem() {
    DefaultConstruct();
}

// 0x00241bc0: ConstrainedParticleSystem::DefaultConstruct (2328 bytes)
void ConstrainedParticleSystem::DefaultConstruct() {
    m_fPrevTimeStep = -1.0f;
    m_fDamping = 0.01f;
    m_bReallyInWater = false;
    m_bReallyInWaterOld = false;
    m_bInWater = false;
    m_pWaterBoxManager = &ZWaterBoxManager::Instance();
    m_pFastBox = 0;
    m_pParticles = 0;
    m_pConstraints = 0;
    m_pSpecialConstraints = 0;
    m_bFollow = true;
    m_iNumParticles = 16;
    m_pParticles = new Particle[m_iNumParticles];
    m_iNumConstraints = 24;
    m_pConstraints = new ParticleConstraint[m_iNumConstraints];
    m_iNumSpecialConstraints = 18;
    m_pSpecialConstraints = new ParticleConstraint[m_iNumSpecialConstraints];

    V3 x;
    V3 v;
    vzero(v);
    if (!bTransformsInited) {
        bTransformsInited = true;
        MakeBaseTransformation(t[0], alphax[0], alphay[0], -15.0f, 65.0f, -30.0f, 10.0f);
        MakeBaseTransformation(t[1], alphax[1], alphay[1], -15.0f, 65.0f, -10.0f, 30.0f);
        MakeBaseTransformation(t[2], alphax[2], alphay[2], -165.0f, -5.0f, -20.0f, 2.0f);
        MakeBaseTransformation(t[3], alphax[3], alphay[3], -165.0f, -5.0f, -2.0f, 20.0f);
        MakeBaseTransformation(t[4], alphax[4], alphay[4], -90.0f, 90.0f, -80.0f, 40.0f);
        MakeBaseTransformation(t[6], alphax[6], alphay[6], -90.0f, 90.0f, -40.0f, 80.0f);
        MakeBaseTransformation(t[5], alphax[5], alphay[5], 0.0f, 100.0f, -90.0f, 10.0f);
        MakeBaseTransformation(t[7], alphax[7], alphay[7], 0.0f, 100.0f, -90.0f, 10.0f);
    }

    SetV3(x, 0.0f, 260.0f, 0.0f);
    m_pParticles[0].Init(x, v, 1.0f);
    SetV3(x, 0.0f, 230.0f, 0.0f);
    m_pParticles[1].Init(x, v, 1.0f);
    SetV3(x, -50.0f, 210.0f, 0.0f);
    m_pParticles[2].Init(x, v, 2.0f);
    SetV3(x, 50.0f, 210.0f, 0.0f);
    m_pParticles[3].Init(x, v, 2.0f);
    SetV3(x, -50.0f, 150.0f, 0.0f);
    m_pParticles[4].Init(x, v, 1.0f);
    SetV3(x, -20.0f, 150.0f, 0.0f);
    m_pParticles[5].Init(x, v, 2.0f);
    SetV3(x, 20.0f, 150.0f, 0.0f);
    m_pParticles[6].Init(x, v, 2.0f);
    SetV3(x, 50.0f, 150.0f, 0.0f);
    m_pParticles[7].Init(x, v, 1.0f);
    SetV3(x, -30.0f, 120.0f, 0.0f);
    m_pParticles[8].Init(x, v, 2.0f);
    SetV3(x, 30.0f, 120.0f, 0.0f);
    m_pParticles[9].Init(x, v, 2.0f);
    SetV3(x, -50.0f, 90.0f, 0.0f);
    m_pParticles[10].Init(x, v, 1.0f);
    SetV3(x, 50.0f, 90.0f, 0.0f);
    m_pParticles[11].Init(x, v, 1.0f);
    SetV3(x, -30.0f, 60.0f, 0.0f);
    m_pParticles[12].Init(x, v, 1.0f);
    SetV3(x, 30.0f, 60.0f, 0.0f);
    m_pParticles[13].Init(x, v, 1.0f);
    SetV3(x, -30.0f, 0.0f, 0.0f);
    m_pParticles[14].Init(x, v, 1.0f);
    SetV3(x, 30.0f, 0.0f, 0.0f);
    m_pParticles[15].Init(x, v, 1.0f);
    SetNumParticles(16, true);

    m_pConstraints[0].Init(m_pParticles[0], m_pParticles[1]);
    m_pConstraints[1].Init(m_pParticles[1], m_pParticles[2]);
    m_pConstraints[2].Init(m_pParticles[1], m_pParticles[3]);
    m_pConstraints[3].Init(m_pParticles[2], m_pParticles[5]);
    m_pConstraints[4].Init(m_pParticles[3], m_pParticles[6]);
    m_pConstraints[5].Init(m_pParticles[1], m_pParticles[5]);
    m_pConstraints[6].Init(m_pParticles[1], m_pParticles[6]);
    m_pConstraints[7].Init(m_pParticles[2], m_pParticles[6]);
    m_pConstraints[8].Init(m_pParticles[3], m_pParticles[5]);
    m_pConstraints[9].Init(m_pParticles[5], m_pParticles[6]);
    m_pConstraints[10].Init(m_pParticles[2], m_pParticles[4]);
    m_pConstraints[11].Init(m_pParticles[3], m_pParticles[7]);
    m_pConstraints[12].Init(m_pParticles[4], m_pParticles[10]);
    m_pConstraints[13].Init(m_pParticles[7], m_pParticles[11]);
    m_pConstraints[14].Init(m_pParticles[5], m_pParticles[8]);
    m_pConstraints[15].Init(m_pParticles[6], m_pParticles[9]);
    m_pConstraints[16].Init(m_pParticles[5], m_pParticles[9]);
    m_pConstraints[17].Init(m_pParticles[6], m_pParticles[8]);
    m_pConstraints[18].Init(m_pParticles[8], m_pParticles[9]);
    m_pConstraints[19].Init(m_pParticles[8], m_pParticles[12]);
    m_pConstraints[20].Init(m_pParticles[9], m_pParticles[13]);
    m_pConstraints[21].Init(m_pParticles[12], m_pParticles[14]);
    m_pConstraints[22].Init(m_pParticles[13], m_pParticles[15]);
    m_pConstraints[23].Init(m_pParticles[2], m_pParticles[3]);
    SetNumConstraints(24);

    CopyPositionsToOkPositions();
    m_pLnkObj = 0;
}

// 0x002424d8: ConstrainedParticleSystem::~ConstrainedParticleSystem (168 bytes)
ConstrainedParticleSystem::~ConstrainedParticleSystem() {
    if (m_pParticles)
        delete m_pParticles;
    if (m_pConstraints)
        delete m_pConstraints;
    if (m_pSpecialConstraints)
        delete m_pSpecialConstraints;
    if (m_pFastBox)
        delete m_pFastBox;
    m_pParticles = 0;
    m_pConstraints = 0;
    m_pSpecialConstraints = 0;
    m_pLnkObj = 0;
}

// 0x0024262c: ConstrainedParticleSystem::GetDistance (108 bytes)
float ConstrainedParticleSystem::GetDistance(int ix1, int ix2) const {
    V3 d;
    vsub(d, m_pParticles[ix1].x, m_pParticles[ix2].x);
    return vlen(d);
}

// 0x00242698: ConstrainedParticleSystem::FindFaces (968 bytes)
void ConstrainedParticleSystem::FindFaces() {
    V3 vMin = { 10000000.0f, 10000000.0f, 10000000.0f };
    V3 vMax = { -10000000.0f, -10000000.0f, -10000000.0f };

    Particle *pCur = m_pParticles;
    for (int i = 0; i < m_iNumParticles; i++) {
        vmin(vMin, pCur->x);
        vmax(vMax, pCur->x);
        vmin(vMin, pCur->ok_x);
        vmax(vMax, pCur->ok_x);
        pCur++;
    }

    vMin[0] -= 15.0f;
    vMin[1] -= 15.0f;
    vMin[2] -= 15.0f;
    vMax[0] += 15.0f;
    vMax[1] += 15.0f;
    vMax[2] += 15.0f;

    V3 pos;
    V3 size;
    vadd(pos, vMin, vMax);
    vscalar(pos, 0.5f);
    vsub(size, vMax, vMin);
    vscalar(size, 0.5f);

    if (!m_pFastBox) {
        M33 m0;
        mreset(m0);
        m_pFastBox = new ZFastBoxColi(10.0f, COLIMASK_Sight);
        m_pFastBox->EnableExtendedMode(true);
        m_pFastBox->SetBox(pos, m0, size, true);
    } else {
        M33 m0;
        mreset(m0);
        float fDeltaY = 0.0f;
        if (m_pLnkObj && m_pLnkObj->IsInElevator())
            fDeltaY = m_pLnkObj->GetElevatorDeltaY();
        if (ZAbs(fDeltaY) > 0.05f)
            m_pFastBox->SetBox(pos, m0, size, true);
        else
            m_pFastBox->SetBox(pos, m0, size, false);
    }

    if (m_pWaterBoxManager) {
        m_bInWater = false;
        m_bReallyInWaterOld = m_bReallyInWater;
        m_bReallyInWater = false;
        const uint32 tot = m_pWaterBoxManager->Count();
        for (uint32 n = 0; n < tot; n++) {
            const ZBaseGeom *pBaseGeom = (*m_pWaterBoxManager)[n]->m_pBaseGeom;
            V3 vPosBox;
            V3 vSizeBox;
            V3 vMinBox;
            V3 vMaxBox;
            bool bOverlap[3];
            pBaseGeom->GetCen(vPosBox);
            pBaseGeom->GetRootPoint(vPosBox);
            pBaseGeom->GetSize(vSizeBox);
            vsub(vMinBox, vPosBox, vSizeBox);
            vadd(vMaxBox, vPosBox, vSizeBox);
            for (int i = 0; i < 3; i++)
                bOverlap[i] = vMinBox[i] <= vMax[i] && vMaxBox[i] >= vMin[i];
            if (bOverlap[0] && bOverlap[1] && bOverlap[2]) {
                m_bInWater = true;
                break;
            }
        }
    }
}

// 0x00242a60: ConstrainedParticleSystem::CollideLineBetweenParticles3 (980 bytes)
void ConstrainedParticleSystem::CollideLineBetweenParticles3(SRagdollCollisionInfo &rColiInfo) {
    SCapsuleColiInfo CapsuleInfo;
    REF *pRef;
    RefRun RRun;

    if (m_pFastBox->GetFacesPtr()) {
        m_pFastBox->GetFacesPtr()->RunInitNxtRef(&RRun);
        for (pRef = m_pFastBox->GetFacesPtr()->RunNxtRefPtr(&RRun); pRef;
            pRef = m_pFastBox->GetFacesPtr()->RunNxtRefPtr(&RRun)) {
            Particle *pParticle1 = &m_pParticles[5];
            Particle *pParticle2 = &m_pParticles[1];
            V3 x2;
            V3 v2;
            V3 diff;
            vcopy(x2, pParticle2->x);
            vsub(diff, x2, pParticle1->x);
            vaddscalar(x2, diff, 0.5f);
            vcopy(v2, pParticle2->v);
            vsub(diff, v2, pParticle1->v);
            vaddscalar(v2, diff, 0.5f);
            int collision = 0;
            while (collision < 2
                && CollideCapsuleAndTriangle(pParticle1->x, x2, 6.0f, reinterpret_cast<SFastBoxColiTri *>(pRef), CapsuleInfo)
                && CapsuleInfo.fPenetrationDepth * CapsuleInfo.fPenetrationDepth > 0.000001f) {
                if (CapsuleInfo.fCapsuleFraction == 1.0f) {
                    PullTriangleCyl2(pParticle1->x, x2, pParticle1->v, v2, CapsuleInfo);
                    vaddscalar(diff, pParticle1->x, x2, 2.0f);
                    vscalar(pParticle2->x, diff, 0.33333334f);
                    vaddscalar(diff, pParticle1->v, v2, 2.0f);
                    vscalar(pParticle2->v, diff, 0.33333334f);
                    rColiInfo.sPartColi[1].bCollision = true;
                    rColiInfo.sPartColi[1].rGeom = *pRef;
                }
                collision++;
            }
            for (int i = 0; i < 15; i++) {
                Particle *pParticle1 = &m_pParticles[g_lSausageA[i]];
                Particle *pParticle2 = &m_pParticles[g_lSausageB[i]];
                int collision = 0;
                while (collision < 2
                    && CollideCapsuleAndTriangle(pParticle1->x, pParticle2->x, g_lSausageRadius[i], reinterpret_cast<SFastBoxColiTri *>(pRef), CapsuleInfo)
                    && CapsuleInfo.fPenetrationDepth * CapsuleInfo.fPenetrationDepth > 0.000001f) {
                    PullTriangleCyl2(pParticle1->x, pParticle2->x, pParticle1->v, pParticle2->v, CapsuleInfo);
                    collision++;
                }
                if (collision) {
                    int idx = -1;
                    switch (i) {
                    case 0:
                        idx = 0;
                        break;
                    case 7:
                        idx = 5;
                        break;
                    case 8:
                        idx = 4;
                        break;
                    case 11:
                        idx = 3;
                        break;
                    case 12:
                        idx = 2;
                        break;
                    }
                    if (idx >= 0) {
                        SPartColi &rPartColi = rColiInfo.sPartColi[idx];
                        rPartColi.bCollision = true;
                        rPartColi.rGeom = *pRef;
                    }
                }
            }
        }
    }
}

// 0x00242e34: ConstrainedParticleSystem::HandleCollision (720 bytes)
bool ConstrainedParticleSystem::HandleCollision(SRagdollCollisionInfo &rColiInfo) {
    Particle *pCur;
    float *x;
    float *v;
    float t;
    V3 newx;
    V3 newv;
    V3 coli_x;
    V3 diff2;
    REF *pRef;

    pCur = &m_pParticles[5];
    x = pCur->x;
    v = pCur->v;
    if (m_pFastBox->GetFacesPtr()) {
        RefRun RRun;
        m_pFastBox->GetFacesPtr()->RunInitNxtRef(&RRun);
        for (pRef = m_pFastBox->GetFacesPtr()->RunNxtRefPtr(&RRun); pRef;
            pRef = m_pFastBox->GetFacesPtr()->RunNxtRefPtr(&RRun)) {
            vsub(diff2, x, pCur->ok_x);
            if (IntersectTriangleAndLine3(coli_x, pCur->ok_x, diff2,
                    reinterpret_cast<SFastBoxColiTri *>(pRef)->m_avVerts[0],
                    reinterpret_cast<SFastBoxColiTri *>(pRef)->m_mTri, t, false)) {
                vcopy(x, coli_x);
                ProjectSphereOutFromPlane(newx, x, newv, v, reinterpret_cast<SFastBoxColiTri *>(pRef)->m_vTriNorm, 15.0f);
                vcopy(x, newx);
                vcopy(v, newv);
            }
        }
    }
    if (m_bFollow)
        CollideLineBetweenParticles3(rColiInfo);
    pCur = &m_pParticles[5];
    x = pCur->x;
    v = pCur->v;
    if (m_pFastBox->GetFacesPtr()) {
        RefRun RRun;
        m_pFastBox->GetFacesPtr()->RunInitNxtRef(&RRun);
        for (pRef = m_pFastBox->GetFacesPtr()->RunNxtRefPtr(&RRun); pRef;
            pRef = m_pFastBox->GetFacesPtr()->RunNxtRefPtr(&RRun)) {
            vsub(diff2, x, pCur->ok_x);
            if (IntersectTriangleAndLine3(coli_x, pCur->ok_x, diff2,
                    reinterpret_cast<SFastBoxColiTri *>(pRef)->m_avVerts[0],
                    reinterpret_cast<SFastBoxColiTri *>(pRef)->m_mTri, t, false)) {
                vcopy(x, coli_x);
                ProjectSphereOutFromPlane(newx, x, newv, v, reinterpret_cast<SFastBoxColiTri *>(pRef)->m_vTriNorm, 15.0f);
                vcopy(x, newx);
                vcopy(v, newv);
            }
        }
    }
    return false;
}

// 0x00243104: ConstrainedParticleSystem::EnforceCrossDotConstraint (796 bytes)
void ConstrainedParticleSystem::EnforceCrossDotConstraint(int ix0, int ixu, int ixv, int ixw) {
    V3 u;
    V3 v;
    V3 w;
    V3 uv;
    V3 vw;
    V3 wu;
    V3 tmp;
    float denom;
    float nom;
    float lambda;

    vsub(u, m_pParticles[ixu].x, m_pParticles[ix0].x);
    vsub(v, m_pParticles[ixv].x, m_pParticles[ix0].x);
    vsub(w, m_pParticles[ixw].x, m_pParticles[ix0].x);
    vcross(uv, u, v);
    vcross(vw, v, w);
    vcross(wu, w, u);
    vcross(tmp, u, wu);
    denom = ZDot(tmp, w);
    vcross(tmp, vw, v);
    denom = denom + ZDot(tmp, w);
    denom = denom + ZDot(uv, uv);
    nom = -ZDot(uv, w);
    if (nom < 0.0f && ZAbs(denom) > 0.00001f) {
        lambda = nom * 0.35f / denom;
        vscalar(tmp, vw, lambda);
        vaddscalar(tmp, wu, lambda);
        vaddscalar(tmp, uv, lambda);
        vaddscalar(m_pParticles[ixu].x, vw, lambda);
        vaddscalar(m_pParticles[ixv].x, wu, lambda);
        vaddscalar(m_pParticles[ixw].x, uv, lambda);
        vsub(m_pParticles[ix0].x, tmp);
    }
}

// 0x00243420: ConstrainedParticleSystem::ZeroOut (2512 bytes)
void ConstrainedParticleSystem::ZeroOut(const int iIters) {
    ParticleConstraint *pCur3;
    ParticleConstraint *pCur4;
    int i;
    int j;

    for (i = 0; i < iIters; i++) {
        if (m_bFollow) {
            M33 pBases[7];
            M33 t2;
            V3 vDiff;
            float fFrac;
            float fProj;

            vadd(&pBases[0][0], m_pParticles[8].x, m_pParticles[9].x);
            vsub(&pBases[0][0], m_pParticles[5].x);
            vsub(&pBases[0][0], m_pParticles[6].x);
            vnorm(&pBases[0][0]);
            vsub(&pBases[0][3], m_pParticles[9].x, m_pParticles[8].x);
            vnorm(&pBases[0][3]);
            vcross(&pBases[0][6], &pBases[0][3], &pBases[0][0]);
            vnorm(&pBases[0][6]);
            mmmul(t2, t[0], pBases[0]);
            AdjustPlane2(8, 12, t2, m_pParticles);
            AdjustCone4(8, 5, 9, 12, t2, alphax[0], alphay[0], m_pParticles);
            mmmul(t2, t[1], pBases[0]);
            AdjustPlane2(9, 13, t2, m_pParticles);
            AdjustCone4(9, 6, 8, 13, t2, alphax[1], alphay[1], m_pParticles);

            vsub(&pBases[1][0], m_pParticles[12].x, m_pParticles[8].x);
            vnorm(&pBases[1][0]);
            vcross(&pBases[1][6], &pBases[0][3], &pBases[1][0]);
            vnorm(&pBases[1][6]);
            vcross(&pBases[1][3], &pBases[1][0], &pBases[1][6]);
            mmmul(t2, t[2], pBases[1]);
            AdjustCone5(12, 8, 9, 14, t2, alphax[2], alphay[2], m_pParticles);
            AdjustCone6(12, 8, 9, 14, t2, alphax[2], alphay[2], m_pParticles);

            vsub(&pBases[2][0], m_pParticles[13].x, m_pParticles[9].x);
            vnorm(&pBases[2][0]);
            vcross(&pBases[2][6], &pBases[0][3], &pBases[2][0]);
            vnorm(&pBases[2][6]);
            vcross(&pBases[2][3], &pBases[2][0], &pBases[2][6]);
            mmmul(t2, t[3], pBases[2]);
            AdjustCone5(13, 9, 8, 15, t2, alphax[3], alphay[3], m_pParticles);
            AdjustCone6(13, 9, 8, 15, t2, alphax[3], alphay[3], m_pParticles);

            vsub(&pBases[3][0], m_pParticles[3].x, m_pParticles[2].x);
            vnorm(&pBases[3][0]);
            vadd(&pBases[3][3], m_pParticles[2].x, m_pParticles[3].x);
            vsub(&pBases[3][3], m_pParticles[5].x);
            vsub(&pBases[3][3], m_pParticles[6].x);
            vnorm(&pBases[3][3]);
            vcross(&pBases[3][6], &pBases[3][3], &pBases[3][0]);
            vcross(&pBases[3][3], &pBases[3][0], &pBases[3][6]);
            mmmul(t2, t[4], pBases[3]);
            AdjustPlane2(3, 7, t2, m_pParticles);
            AdjustCone4(3, 6, 1, 7, t2, alphax[4], alphay[4], m_pParticles);

            vsub(&pBases[5][0], m_pParticles[7].x, m_pParticles[3].x);
            vnorm(&pBases[5][0]);
            vcross(&pBases[5][6], &pBases[0][3], &pBases[5][0]);
            vnorm(&pBases[5][6]);
            vcross(&pBases[5][3], &pBases[5][0], &pBases[5][6]);
            mmmul(t2, t[5], pBases[5]);
            AdjustCone6(7, 3, 6, 11, t2, alphax[5], alphay[5], m_pParticles);
            for (int i2 = 0; i2 < 4; i2++) {
                EnforceCrossDotConstraint(3, 7, 6, 11);
                EnforceCrossDotConstraint(3, 6, 1, 11);
            }

            vscalar(&pBases[4][0], &pBases[3][0], -1.0f);
            vscalar(&pBases[4][3], &pBases[3][3], -1.0f);
            vcopy(&pBases[4][6], &pBases[3][6]);
            mcpy(t2, t[6]);
            mmmul(t2, t[6], pBases[4]);
            AdjustPlane2(2, 4, t2, m_pParticles);
            AdjustCone4(2, 5, 1, 4, t2, alphax[6], alphay[6], m_pParticles);

            vsub(&pBases[6][0], m_pParticles[4].x, m_pParticles[2].x);
            vnorm(&pBases[6][0]);
            vcross(&pBases[6][6], &pBases[0][3], &pBases[6][0]);
            vnorm(&pBases[6][6]);
            vcross(&pBases[6][3], &pBases[6][0], &pBases[6][6]);
            mmmul(t2, t[7], pBases[6]);
            AdjustCone6(4, 2, 5, 10, t2, alphax[7], alphay[7], m_pParticles);
            for (int i2 = 0; i2 < 4; i2++) {
                EnforceCrossDotConstraint(2, 5, 4, 10);
                EnforceCrossDotConstraint(2, 1, 5, 10);
            }

            fFrac = 0.1f;
            vsub(vDiff, m_pParticles[13].x, m_pParticles[12].x);
            fProj = ZDot(vDiff, &pBases[0][3]);
            if (fProj < 10.0f) {
                vaddscalar(m_pParticles[12].x, &pBases[0][3], (fProj * 0.5f - 5.0f) * fFrac);
                vaddscalar(m_pParticles[13].x, &pBases[0][3], (fProj * -0.5f + 5.0f) * fFrac);
            }
            vsub(vDiff, m_pParticles[15].x, m_pParticles[14].x);
            fProj = ZDot(vDiff, &pBases[0][3]);
            if (fProj < 10.0f) {
                vaddscalar(m_pParticles[14].x, &pBases[0][3], (fProj * 0.5f - 5.0f) * fFrac);
                vaddscalar(m_pParticles[15].x, &pBases[0][3], (fProj * -0.5f + 5.0f) * fFrac);
            }
        }
        for (int k = 0; k < 4; k++) {
            pCur4 = m_pSpecialConstraints;
            for (j = 0; j < m_iNumSpecialConstraints; j++) {
                AdjustSpecialConstraint(pCur4->m_pPar1->x, pCur4->m_pPar2->x, pCur4->m_pPar1->mass, pCur4->m_pPar2->mass, pCur4->m_fDist);
                pCur4++;
            }
            pCur3 = m_pConstraints;
            for (j = 0; j < m_iNumConstraints; j++) {
                AdjustPart2(pCur3->m_pPar1->x, pCur3->m_pPar2->x, pCur3->m_pPar1->mass, pCur3->m_pPar2->mass, pCur3->m_fDist);
                pCur3++;
            }
        }
    }
}

// 0x00243df0: ConstrainedParticleSystem::MoveRagdoll (2164 bytes)
OBM_FN float ConstrainedParticleSystem::MoveRagdoll(SRagdollCollisionInfo &rColiInfo, float fTimeStep, bool bDragged) {
    int iSubSteps = 2;
    m_fPrevTimeStep = fTimeStep;
    {
        Particle *pCur = m_pParticles;
        for (int i = 0; i < m_iNumParticles; i++) {
            vaddscalar(pCur->oldx, pCur->x, pCur->v, fTimeStep * (-1.0f / iSubSteps) * 50.0f);
            pCur++;
        }
    }

    float coeff = powf(1.0f - m_fDamping, fTimeStep * 50.0f / iSubSteps);
    const float factoracc = fTimeStep * fTimeStep * iSubSteps / (iSubSteps * iSubSteps);
    const float factorvel = fTimeStep / iSubSteps;
    const float fGravity = g_lGravity * factoracc * 0.666667f;

    for (int a = 0; a < iSubSteps; a++) {
        Particle *pCur;
        int i;
        ZeroOut(3);
        if (!m_bInWater) {
            pCur = m_pParticles;
            for (i = 0; i < m_iNumParticles; i++) {
                V3 diff;
                vsub(diff, pCur->x, pCur->oldx);
                vcopy(pCur->oldx, pCur->x);
                if (pCur->mass < 10000.0f) {
                    vaddscalar(pCur->x, diff, coeff);
                    pCur->x[1] -= fGravity;
                }
                pCur++;
            }
        } else {
            m_bReallyInWater = false;
            Particle *pCur = m_pParticles;
            V3 diff;
            V3 remember;
            for (int i = 0; i < m_iNumParticles; i++) {
                vcopy(remember, pCur->x);
                if (pCur->mass < 10000.0f) {
                    bool bParticleInWater = false;
                    float fGrace = 25.0f;
                    const ZWaterBox *pBox = 0;
                    V3 vPosBox;
                    V3 vSizeBox;
                    V3 vMinBox;
                    V3 vMaxBox;
                    if (m_pWaterBoxManager) {
                        const uint32 tot = m_pWaterBoxManager->Count();
                        for (uint32 n = 0; n < tot; n++) {
                            pBox = (*m_pWaterBoxManager)[n];
                            pBox->GetCen(vPosBox);
                            pBox->GetRootPoint(vPosBox);
                            pBox->GetSize(vSizeBox);
                            vsub(vMinBox, vPosBox, vSizeBox);
                            vadd(vMaxBox, vPosBox, vSizeBox);
                            vMaxBox[1] -= fast_sin(g_pSysInterface->FrameTime + (pCur->x[0] + pCur->x[2]) * 0.02f) * 7.0f + 3.0f;
                            if (vMinBox[0] <= pCur->x[0] && pCur->x[0] <= vMaxBox[0]
                                && vMinBox[1] <= pCur->x[1] && pCur->x[1] <= vMaxBox[1] + fGrace
                                && vMinBox[2] <= pCur->x[2] && pCur->x[2] <= vMaxBox[2]) {
                                bParticleInWater = true;
                                m_bReallyInWater = true;
                                rColiInfo.bInWater = true;
                                rColiInfo.rWaterBox = pBox->GetRef();
                                break;
                            }
                        }
                    }
                    if (!bParticleInWater || !pBox) {
                        vsub(diff, pCur->x, pCur->oldx);
                        vscalar(pCur->v, diff, coeff);
                        if (pCur->mass < 10000.0f) {
                            vadd(pCur->x, pCur->v);
                            pCur->x[1] -= fGravity;
                        }
                    } else {
                        vsub(diff, pCur->x, pCur->oldx);
                        vscalar(pCur->v, diff, 0.9f);
                        if (pCur->mass < 10000.0f) {
                            vadd(pCur->x, pCur->v);
                            float fRatio = (pCur->x[1] - vMaxBox[1]) / fGrace;
                            if (fRatio < -0.5f)
                                fRatio = -0.5f;
                            if (fRatio > 1.0f)
                                fRatio = 1.0f;
                            bool useCurrent = false;
                            if (fRatio <= 0.0f) {
                                V3 current;
                                vcopy(current, pBox->m_vCurrent);
                                if (vlen2(current) > 0.0f) {
                                    useCurrent = true;
                                    pBox->GetRootVect(current);
                                    vaddscalar(pCur->x, current, factorvel);
                                }
                            }
                            if (!useCurrent)
                                pCur->x[1] -= fRatio * fGravity;
                        }
                    }
                }
                vcopy(pCur->oldx, remember);
                pCur++;
            }
        }
        pCur = m_pParticles;
        for (i = 0; i < m_iNumParticles; i++) {
            vsub(pCur->v, pCur->x, pCur->oldx);
            pCur++;
        }
        FindFaces();
        HandleCollision(rColiInfo);
        pCur = m_pParticles;
        for (i = 0; i < m_iNumParticles; i++) {
            vsub(pCur->oldx, pCur->x, pCur->v);
            vcopy(pCur->ok_x, pCur->x);
            pCur++;
        }
    }

    V3 vSum;
    vzero(vSum);
    Particle *pCur = m_pParticles;
    for (int i = 0; i < m_iNumParticles; i++) {
        vsub(pCur->v, pCur->x, pCur->oldx);
        vscalar(pCur->v, iSubSteps / (fTimeStep * 50.0f));
        vadd(vSum, pCur->v);
        pCur++;
    }
    return vlen(vSum) / fTimeStep;
}

// 0x00244664: ConstrainedParticleSystem::MoveRigidBody (384 bytes)
void ConstrainedParticleSystem::MoveRigidBody(float fTimeStep) {
    float fTimeRatio = 1.0f;
    if (m_fPrevTimeStep > 0.0f)
        fTimeRatio = fTimeStep / m_fPrevTimeStep;
    m_fPrevTimeStep = fTimeStep;
    Particle *particle = m_pParticles;
    fTimeRatio = ZMAX(fTimeRatio, 0.2f);
    fTimeRatio = ZMIN(fTimeRatio, 5.0f);
    const float fGravityStep = g_lGravity * (fTimeStep * fTimeStep) * 1.333333f;
    const float fVelocityScale = powf(0.96f, fTimeStep * 19.999998f) * fTimeRatio;
    for (int i = 0; i < m_iNumParticles; i++) {
        V3 delta;
        vsub(delta, particle->x, particle->oldx);
        vcopy(particle->oldx, particle->x);
        if (particle->mass < 10000.0f) {
            vaddscalar(particle->x, delta, fVelocityScale);
            particle->x[1] -= fGravityStep;
        }
        particle++;
    }
}

// 0x002447e4: ConstrainedParticleSystem::ProjectConstraints2 (768 bytes)
void ConstrainedParticleSystem::ProjectConstraints2(int iters) {
    V3 d1;
    V3 d2;
    V3 d3;
    V3 n;
    Particle *pP1;
    Particle *pP2;

    vsub(d1, m_pParticles[1].x, m_pParticles[4].x);
    vsub(d2, m_pParticles[2].x, m_pParticles[4].x);
    vsub(d3, m_pParticles[3].x, m_pParticles[4].x);
    vcross(n, d2, d1);
    if (ZDot(n, d3) < 0.0f) {
        float lmax = 0.0f;
        uint32 imax = 0;
        for (uint32 ix = 1; ix < 5; ix++) {
            V3 diff;
            vsub(diff, m_pParticles[ix].x, m_pParticles[ix].oldx);
            const float len2 = vlen2(diff);
            if (lmax < len2) {
                lmax = len2;
                imax = ix;
            }
        }
        Particle tmp = m_pParticles[imax];
        m_pParticles[imax] = m_pParticles[(imax & 3) + 1];
        m_pParticles[(imax & 3) + 1] = tmp;
    }
    for (int i = 0; i < iters; i++) {
        ParticleConstraint *pCur3 = m_pConstraints;
        for (int j = 0; j < m_iNumConstraints; j++) {
            pP1 = pCur3->m_pPar1;
            pP2 = pCur3->m_pPar2;
            AdjustPart2rigid(pP1->x, pP2->x, pP1->mass, pP2->mass, pCur3->m_fDist);
            pCur3++;
        }
    }
}

// 0x00451764: ConstrainedParticleSystem::Init (8 bytes)
void ConstrainedParticleSystem::Init() {}

