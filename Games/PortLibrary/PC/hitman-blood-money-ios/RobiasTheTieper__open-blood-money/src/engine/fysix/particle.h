#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_PARTICLE_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_PARTICLE_H

#include "openblood/engine_types.h"
#include "engine/fysix/fysix_vector.h"

class ISerializerStream;

// The collision box is owned by the collision header; this file only holds a
// pointer to it. Including it keeps one definition in scope (a second opaque
// copy here collides with the recovered class in every unit that sees both).
#include "engine/zstdlib/fastboxcoli.h"

class ZLNKOBJ;
class ZWaterBoxManager;
struct SRagdollCollisionInfo;

struct SCapsuleColiInfo {
    V3 vTowardSurface;            // 0x00
    float fCapsuleFraction;           // 0x0c
    float fPenetrationDepth;  // 0x10
};

struct Particle {
    V3 ok_x;     // 0x00
    V3 x;        // 0x0c
    V3 oldx;     // 0x18
    V3 v;        // 0x24
    float mass;  // 0x30

    Particle();
    void Init(const float *x0, const float *v0, float mass0);
    void SetMass(float fMass) { mass = fMass; }
};

class ParticleConstraint {
public:
    ParticleConstraint();
    void Init(Particle &par1, Particle &par2, float dist);
    void Init(Particle &par1, Particle &par2);
    void ComputeDistance();

    Particle *m_pPar1;  // 0x0
    Particle *m_pPar2;  // 0x4
    float m_fDist;      // 0x8
};

class ParticleSystem {
public:
    virtual void Init() = 0;
    virtual ~ParticleSystem() {}
};

class ConstrainedParticleSystem : public ParticleSystem {
public:
    ConstrainedParticleSystem(int iType, int nMaxNumParticles);
    ConstrainedParticleSystem();
    virtual void Init();
    virtual ~ConstrainedParticleSystem();
    virtual void InitOkX();

    void SetDamping(float fDamping) { m_fDamping = fDamping; }
    void SetLnkObj(const ZLNKOBJ *pLnkObj) { m_pLnkObj = pLnkObj; }
    void SetNumParticles(int n, bool bCritical);
    void SetNumSpecConstraints(int n);
    void SetNumConstraints(int n);
    void LoadSave(ISerializerStream &stream, const bool isSaving);
    void LoadSaveParticles(ISerializerStream &stream, const bool isSaving);
    void LoadSaveConstraints(ISerializerStream &stream, const bool isSaving);
    Particle *GetParticles() const { return m_pParticles; }
    void SetParticleMass(int i, float fMass) { GetParticles()[i].SetMass(fMass); }
    void GetParticlePos(int i, float *pos) const;
    void GetParticleOKPos(int i, float *pos) const;
    void GetParticleOldPos(int i, float *oldpos) const;
    void GetParticleVel(int i, float *vel) const;
    void GetParticleValues(int i, float *pos, float *v, float &mass) const;
    void GetParticleValues(int i, float *pos, float *v, float &mass, float *oldpos) const;
    void SetParticlePos(int i, const float *pos);
    void SetParticleOKPos(int i, const float *ok_x);
    void SetParticleOldPos(int i, const float *oldpos);
    void SetParticleVel(int i, const float *vel);
    void SetParticleValues(int i, const float *pos, const float *v, float mass, const float *oldpos);
    void InitParticle(int i, float *x, float *v, float mass);
    void InitConstraint(int i, int ix1, int ix2);
    void InitSpecialConstraint(int i, int ix1, int ix2, float fDist);
    void ComputeDistances();
    void BlowBomb(const float *pos, const float fForce0);
    void BlowDirBomb(const float *pos, const float fForce0, const float *dir);
    void EnforceCrossDotConstraint(int ix0, int ixu, int ixv, int ixw);
    void FindFaces();
    bool HandleCollision(SRagdollCollisionInfo &rColiInfo);
    float MoveRagdoll(SRagdollCollisionInfo &rColiInfo, float fTimeStep, bool bDragged);
    void MoveRigidBody(float fTimeStep);
    void ProjectConstraints2(int iters);
    void ZeroOut(const int iIters);

private:
    inline void CopyPositionsToOkPositions();
    void DefaultConstruct();
    float GetDistance(int ix1, int ix2) const;
    void CollideLineBetweenParticles3(SRagdollCollisionInfo &rColiInfo);

    static ZWaterBoxManager *m_pWaterBoxManager;

    Particle *m_pParticles;                   // 0x04
    ParticleConstraint *m_pConstraints;       // 0x08
    ParticleConstraint *m_pSpecialConstraints; // 0x0c
    int m_iNumParticles;                      // 0x10
    int m_iNumConstraints;                    // 0x14
    int m_iNumSpecialConstraints;             // 0x18
    bool m_bFollow;                           // 0x1c
    float m_fPrevTimeStep;                    // 0x20
    float m_fDamping;                         // 0x24
    ZFastBoxColi *m_pFastBox;                 // 0x28
    bool m_bInWater;                          // 0x2c
    bool m_bReallyInWater;                    // 0x2d
    bool m_bReallyInWaterOld;                 // 0x2e
    const ZLNKOBJ *m_pLnkObj;                 // 0x30
};

inline void ConstrainedParticleSystem::CopyPositionsToOkPositions() {
    Particle *p = m_pParticles;
    if (m_iNumParticles > 0) {
        int remaining = m_iNumParticles;
        do {
            vcopy(p->ok_x, p->x);
            p++;
        } while (--remaining);
    }
}

typedef char check_capsulecoliinfo_size[(sizeof(SCapsuleColiInfo) == 0x14) ? 1 : -1];
typedef char check_particle_size[(sizeof(Particle) == 0x34) ? 1 : -1];
typedef char check_particleconstraint_size[(sizeof(void *) != 4 || (sizeof(ParticleConstraint) == 0xc)) ? 1 : -1];
typedef char check_constrainedparticlesystem_size[(sizeof(void *) != 4 || (sizeof(ConstrainedParticleSystem) == 0x34)) ? 1 : -1];

#endif
