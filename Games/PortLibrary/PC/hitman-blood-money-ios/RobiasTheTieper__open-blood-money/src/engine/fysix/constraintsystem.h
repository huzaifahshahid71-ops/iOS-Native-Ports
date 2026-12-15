#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_CONSTRAINTSYSTEM_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_CONSTRAINTSYSTEM_H

#include "openblood/engine_types.h"

struct REFTAB;

namespace Fysix {

struct PP_Par {
    float x;        // 0x00
    float y;        // 0x04
    float z;        // 0x08
    float m;        // 0x0c
    float r;        // 0x10
    uint32 fixed;   // 0x14
};

struct PP_Grp {
    uint16 type;    // 0x0
    uint16 enabled; // 0x2
    float g;        // 0x4
    float m;        // 0x8
    float e;        // 0xc
};

struct PP_Con {
    uint32 g;       // 0x0
    uint16 x1;      // 0x4
    uint16 x2;      // 0x6
};

struct PP_Bdy {
    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
    float r0x;  // 0x0c
    float r0y;  // 0x10
    float r0z;  // 0x14
    float r1x;  // 0x18
    float r1y;  // 0x1c
    float r1z;  // 0x20
    float r2x;  // 0x24
    float r2y;  // 0x28
    float r2z;  // 0x2c
};

// One element of the singly linked, owning lists PP_ keeps for each particle
// kind. The destructor deletes the rest of the list and the payload.
template <class T>
struct SLinkedObj {
    T *obj;              // 0x0
    SLinkedObj<T> *next; // 0x4

    ~SLinkedObj() {
        delete next;
        delete obj;
    }

    static SLinkedObj<T> *Create() {
        SLinkedObj<T> *node = new SLinkedObj<T>;
        node->next = 0;
        node->obj = new T;
        return node;
    }
};

typedef SLinkedObj<PP_Par> PrePar;
typedef SLinkedObj<PP_Grp> PreGrp;
typedef SLinkedObj<PP_Con> PreCon;
typedef SLinkedObj<PP_Bdy> PreBdy;

struct PP_ {
    PP_() : particles(0), groups(0), constraints(0), bodies(0) {}

    float fx;            // 0x00
    float fy;            // 0x04
    float fz;            // 0x08
    uint16 type;         // 0x0c
    uint16 itors;        // 0x0e
    float damping;       // 0x10
    uint16 p_cnt;        // 0x14
    uint16 g_cnt;        // 0x16
    uint16 c_cnt;        // 0x18
    uint16 b_cnt;        // 0x1a
    uint32 ghost;        // 0x1c
    PrePar *particles;   // 0x20
    PreGrp *groups;      // 0x24
    PreCon *constraints; // 0x28
    PreBdy *bodies;      // 0x2c

    ~PP_();
};

inline PP_::~PP_() {
    delete particles;
    delete groups;
    delete constraints;
    delete bodies;
}

typedef PP_ PreProcessor;

struct SParticle {
    V3 x;        // 0x00 position
    V3 o;        // 0x0c previous position
    float m;     // 0x18 mass; masses at or above sm_INFINITE are locked
    float r;     // 0x1c radius
    uint32 d;    // 0x20
};

struct SConstraintIndex {
    uint16 ix1;
    uint16 ix2;
};

struct SConstraintProps {
    float restLengthSqr;
    float weightedInvMass;
};

struct SConstraint {
    SConstraintIndex indices;
    SConstraintProps property;
};

struct SLoadSavePar {
    V3 pos;
    float mass;
    uint32 degree;
};

struct SLoadSaveCon {
    uint16 index1;
    uint16 index2;
};

struct SLoadSave {
    V3 ref_point;
    uint16 used_pars;
    SLoadSavePar *pars;
    uint16 own_cons;
    SLoadSaveCon *cons;
};

struct SSimResult {
    float energy;   // 0x00
    bool collision; // 0x04
    bool fracture;  // 0x05
};

class ZConstraintBody;

struct SLinkage {
    SConstraint con;
    const ZConstraintBody *target;
};

enum EManifold {
    eVOID = 0,
    eCURVE = 1,
    eSURFACE = 2,
    eSOLID = 3
};

enum EGroupType {
    eNONE = 0,
    eLENGTH = 1,
    eBEND = 2,
    eBREAK = 3
};

class ZConstraintGroup;

class ZConstraintSystem {
    friend class ZConstraintBody;
    friend class ZConstraintGroup;

public:
    ZConstraintSystem();
    virtual ~ZConstraintSystem();
    bool Init(const PP_ &preProcessor);
    void Clear();
    inline ZConstraintBody *GetBody(uint16 wBody) const;
    uint16 GetBodyCount() const { return m_wBodsCount; }

    static const float sm_TIMESTEP;
    static const float sm_DISABLED;
    static const float sm_STRENGTH;
    static const float sm_ABERRATION;
    static const float sm_STRAIN;
    static const float sm_INFINITE;

protected:
    inline SParticle &GetParticle(uint16 wIndex) const;
    void Integration(const ZConstraintBody &body, const V3 &moved);

private:
    bool InitManifold(uint16 type);
    bool InitGroups();
    bool InitConstraints();

    ZConstraintBody *m_pBodies;         // 0x04
    SParticle *m_pPars;                 // 0x08
    ZConstraintGroup *m_pGrps;          // 0x0c
    SConstraintIndex *m_pConsIndex;     // 0x10
    SConstraintProps *m_pConsProps;     // 0x14
    uint16 m_wBodyPars;                 // 0x18
    uint16 m_wBodsCount;                // 0x1a
    uint16 m_wParsCount;                // 0x1c
    uint16 m_wGrpsCount;                // 0x1e
    uint16 m_wConsCount;                // 0x20
    unsigned char unknown_022[2];
    V3 m_vPersistentForces;             // 0x24
    EManifold m_iBodyType;              // 0x30
    uint16 m_wIterations;               // 0x34
    unsigned char unknown_036[2];
    float m_fTimeStepSqr;               // 0x38
    float m_fInvTimeStep;               // 0x3c
    float m_fDamping;                   // 0x40
};

inline SParticle &ZConstraintSystem::GetParticle(uint16 wIndex) const {
    return m_pPars[wIndex];
}

class ZConstraintBody {
    friend class ZConstraintGroup;
    friend class ZConstraintSystem;

public:
    ZConstraintBody();
    virtual ~ZConstraintBody();
    bool Stabilize(bool integrate, uint16 iterations);
    bool SetReferencePosition(const V3 &p0);
    bool IsLocked(uint16 par) const;
    bool LockParticle(uint16 par);
    bool ReleaseParticle(uint16 par);
    bool ReleaseAllParticles();
    float AverageStrain(uint16 &id) const;
    ZConstraintBody &Linkage(const ZConstraintBody *body, uint16 srcLinkPar, uint16 bodyLinkPar);
    const V3 &GetFracVel() const { return m_FracVel; }
    void GetFracId(uint16 &id) const { id = m_wFracId; }
    float KineticEnergy() const;
    bool MoveParticle(uint16 par, const V3 &displacement, bool moveFixed, bool resetVelocity);
    bool GetParticlePos(V3 &pos, uint16 par) const;
    bool GetParticleMass(float &mass, uint16 par) const;
    bool GetParticleRadius(float &radius, uint16 par) const;
    bool Save(SLoadSave &info) const;
    bool Load(const SLoadSave &info);
    SSimResult Simulate(const V3 &p0, const REFTAB *faces);
    bool HandleCollision(const REFTAB *faces, bool penetrations, bool collisions);

private:
    inline SParticle &GetParticle(uint16 wParticle) const;

    ZConstraintSystem *m_pOwner;    // 0x04
    SLinkage *m_sLinkage;           // 0x08
    SConstraintIndex *m_pIndex;     // 0x0c
    uint16 m_wParsOffset;           // 0x10
    uint16 m_wGhostCount;           // 0x12
    uint16 m_wFracId;               // 0x14
    unsigned char unknown_016[2];
    V3 m_FracVel;                   // 0x18
    V3 m_LastPos;                   // 0x24
};

inline ZConstraintBody *ZConstraintSystem::GetBody(uint16 wBody) const {
    if (wBody < m_wBodsCount)
        return &m_pBodies[wBody];
    return 0;
}

typedef void (ZConstraintGroup::*ZConstraintGroupSolver)(const ZConstraintBody &, const SConstraintProps &, const SConstraintIndex &);

class ZConstraintGroup {
    friend class ZConstraintBody;
    friend class ZConstraintSystem;

public:
    ZConstraintGroup();
    virtual ~ZConstraintGroup();
    bool Init();
    bool Enabled() const;
    void Solve(const ZConstraintBody &body);

private:
    SConstraintProps *ConsPropsStart() const;
    SConstraintIndex *ConsIndexStart(const ZConstraintBody &body) const;
    void QuickSolver(const ZConstraintBody &body, const SConstraintProps &prop, const SConstraintIndex &idx);
    void NormalSolver(const ZConstraintBody &body, const SConstraintProps &prop, const SConstraintIndex &idx);
    void LinkSolver(const SLinkage &con);
    bool HandleFracture(ZConstraintBody &body, uint16 &id, V3 &vel);
    bool Strain(const ZConstraintBody &body, float &strain, uint16 &amount, uint16 &strainPar) const;

    ZConstraintSystem *m_pOwner;            // 0x04
    EGroupType m_eType;                     // 0x08
    bool m_bEnable;                         // 0x0c
    ZConstraintGroupSolver m_pmfSolver;     // 0x10
    uint16 m_wConsStart;                    // 0x18
    uint16 m_wConsCount;                    // 0x1a
    float m_fStrength;                      // 0x1c
    float m_fAberration;                    // 0x20
    float m_fStrain;                        // 0x24
    float m_fQuickAberration;               // 0x28
    float m_fQuickStrain;                   // 0x2c
    float m_fQuickStrength;                 // 0x30
};

inline SConstraintProps *ZConstraintGroup::ConsPropsStart() const {
    return m_pOwner->m_pConsProps + m_wConsStart;
}

inline SConstraintIndex *ZConstraintGroup::ConsIndexStart(const ZConstraintBody &body) const {
    if (body.m_pIndex)
        return body.m_pIndex + m_wConsStart;
    return m_pOwner->m_pConsIndex + m_wConsStart;
}

typedef char check_zconstraintsystem_size[(sizeof(void *) != 4 || (sizeof(ZConstraintSystem) == 0x44)) ? 1 : -1];
typedef char check_sloadsave_size[(sizeof(void *) != 4 || (sizeof(SLoadSave) == 0x1c)) ? 1 : -1];
typedef char check_zconstraintbody_size[(sizeof(void *) != 4 || (sizeof(ZConstraintBody) == 0x30)) ? 1 : -1];
typedef char check_zconstraintgroup_size[(sizeof(void *) != 4 || (sizeof(ZConstraintGroup) == 0x34)) ? 1 : -1];

}

#endif
