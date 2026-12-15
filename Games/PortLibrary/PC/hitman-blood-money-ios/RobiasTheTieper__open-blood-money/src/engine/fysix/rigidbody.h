#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_RIGIDBODY_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_RIGIDBODY_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
class ZGEOM;
#include "engine/geomsbase/zsndobj.h"
#include "engine/fysix/particle.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/enginedata/materialdescriptiondb.h"

class ZBaseGeom;
class ZCollisionBox;
class ISerializerStream;
struct SRigidBodyVelocity {
    M33 m_mOldMat;  // 0x00
    M33 m_mMat;     // 0x24
    V3 m_vOldPos;   // 0x48
    V3 m_vPos;      // 0x54
    float m_fTime;  // 0x60
};

struct SHitInfo;
struct STempStripsUniqueId;

struct STempStrips {
    STempStrips *pNext;                 // 0x00
    uint32 lNrEntries;                  // 0x04
    uint32 lNrStrips;                   // 0x08
    uint32 *pRawEntryIndices;           // 0x0c
    float *pVertices;                   // 0x10
    float *pNormals;                    // 0x14
    float *pUVCds;                      // 0x18
    uint32 *pColors;                    // 0x1c
    uint32 *pLengths;                   // 0x20
    float *pTangents;                   // 0x24
    float *pBinormals;                  // 0x28
    uint32 lTextureId;                  // 0x2c
    uint32 lSpecularMapId;              // 0x30
    uint32 lSpecularColor;              // 0x34
    uint32 lNormalMapId;                // 0x38
    uint32 lDrawMode;                   // 0x3c
    STempStripsUniqueId *pUniqueId;     // 0x40
    uint32 lColiBits;                   // 0x44
    float fAngle1;                      // 0x48
    float fOpacity1;                    // 0x4c
    float fAngle2;                      // 0x50
    float fOpacity2;                    // 0x54
    float fNear1;                       // 0x58
    float fNear2;                       // 0x5c
    float fFar1;                        // 0x60
    float fFar2;                        // 0x64
    float fDisableDot3AtDist;           // 0x68
    float fDisableSpecularAtDist;       // 0x6c
};

typedef char check_stempstrips_size[(sizeof(void *) != 4 || (sizeof(STempStrips) == 0x70)) ? 1 : -1];

// CRigidBody gives its pool slot back through the manager that owns the pools.
#include "engine/zstdlib/zenginecomponents.h"
#include "engine/fysix/rigidbodypool.h"

struct SExplosion {
    V3 poi;          // 0x00
    float strength;  // 0x0c
};

struct SVertexRep {
    float c[4];
    float fQuadSum;
};

enum ERigidBodyStatus {
    RIGIDBODY_Initialized = 0x1,
    RIGIDBODY_Enabled = 0x2,
    RIGIDBODY_Frozen = 0x4,
    RIGIDBODY_RemoveAfterUse = 0x8,
    RIGIDBODY_SendImpactEvent = 0x10,
    RIGIDBODY_StatusBit5 = 0x20
};
struct CRigidBodyLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class CRigidBody : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend struct CRigidBodyLayoutCheck;
    friend class ZRigidBodyPool;
    friend class ZHM3ClipParticleControl;
    friend class ZLNKWHANDS;

public:
    CRigidBody();
    void GetFrozen(bool &bFrozen);
    void GetRemoveAfterUse(bool &bRemoveAfterUse);
    virtual ~CRigidBody();
    bool PostLoad(ISerializerStream &stream);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    virtual void SetVelocity(const SRigidBodyVelocity &rVel);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static const char *NAME;
    void Init();
    void Init2();
    void CopyData(ZEventBase *pSource);
    void End();
    void UpdateElevatorState();
    void SetRemoveAfterUse(const bool &bRemoveAfterUse);
    void SetFrozen(const bool &frozen);
    void SetPos(const float *vPos);
    void SetupTransform();
    float GetElevatorDeltaY();
    bool Activated() const {
        const uint32 &statusWord = reinterpret_cast<const uint32 &>(m_Status);
        return (statusWord & (RIGIDBODY_Initialized | RIGIDBODY_Enabled)) == (RIGIDBODY_Initialized | RIGIDBODY_Enabled);
    }

private:
    uint16 m_id;                            // 0x30 object identifier
    unsigned char unknown_032[2];           // 0x32 alignment
    ConstrainedParticleSystem m_Particles;  // 0x34 rigid-body particle solver
    V3 m_Centroid;                          // 0x68 world-space centroid
    V3 m_LocalCentroid;                     // 0x74 body-space centroid
    M33 m_QMat;                             // 0x80 orientation matrix
    V3 m_QPos;                              // 0xa4 position
    SVertexRep *m_pVertexReps;              // 0xb0 collision vertex repetitions
    uint32 m_nNumVertices;                  // 0xb4 vertex count
    ZBaseGeom *m_pHitAnything;              // 0xb8 last geometry hit
    uint32 m_iColiMaterialDescId;           // 0xbc collision material descriptor
    V3 m_OldPos;                            // 0xc0 previous position
    uint16 m_nTimeOut;                      // 0xcc sleep timeout in frames
    uint16 m_iStopCount;                    // 0xce frames below the sleep threshold
    float m_fWeightedSpeed;                 // 0xd0 weighted speed
    float m_fThreshold;                     // 0xd4 sleep threshold
    float m_fLastNrg;                       // 0xd8 previous kinetic energy
    TIMETYPE m_fLastHitTime;                // 0xdc time of the last impact
    uint16 m_iImpactNum;                    // 0xe0 impact counter
    unsigned char unknown_0e2[2];           // 0xe2 alignment
    AUDIOREF m_rMaterial;                   // 0xe4 material sound reference
    uint8 m_Status;                         // 0xe8 body status flags
    unsigned char unknown_0e9[3];           // 0xe9 alignment
    REF m_rContainingElevator;              // 0xec elevator this body rides, if any
    bool m_bDoNotAddSoundEvent;             // 0xf0 suppress automatic impact sounds
    unsigned char unknown_0f1[3];           // 0xf1 alignment

    void Setup();
    void Setup2();
    uint32 GetVertices(V3 *pVertices, bool bUseBBox) const;
    void InitCentroid(V3 *pVertices);
    void InitVertexReps(V3 *pVertices);
    void Tetrahedron(float *x1, float *x2, float *x3, float *x4);
    void SetMatPosFromTetrahedron();
    static ZMessageResolver m_msgProjectileHit;
    static ZMessageResolver m_msgExplodeBomb;
    static ZMessageResolver m_msgIKBomb_Explode;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgFreeze;
    static ZMessageResolver m_msgThaw;
    static ZMessageResolver m_msgSetPos;
    static ZMessageResolver m_msgSetVelocity;
    static ZMessageResolver m_msgSetMaterial;
    static ZMessageResolver m_msgSendImpactEvent;
    static ZMessageResolver m_msgCollision;
    static ZMessageResolver m_msgRemove;
    static ZMessageResolver m_msgRequestDeltaY;
    static ZMessageResolver m_msgGetElevBound;
    static ZMessageResolver m_msgGetHatch;
    static TAudioPropertyID m_MaterialProperty_SoundMaterial;
    void InitParticles();
    bool AddVertex(V3 *pVertices, const float *v0, uint32 &lNumVertices, float fPrecision) const;
    void AddBBox(V3 *pVertices, uint32 &lNumVertices, const float *center, const float *size) const;
    bool AddVertices(const ZBaseGeom *pBaseGeom, V3 *pVertices, uint32 &lNumVertices) const;
    float KineticEnergy(float *avgvel) const;
    void Enable();
    void Disable();
    void DisableRemove(bool bForceRemoval);
    void HandleHit(const SHitInfo *pData);
    void HandleExplodeBomb(const SExplosion *pData);
    void PlaySound();
    float Move(float fTimeStep);
    void Impact(const float *p0, const float *f);
    void Impact(const float *f, const float *c, float sum);
    void AdjustFace2(float *x1, float *v1, float m1, float *x2, float *v2, float m2,
        float *x3, float *v3, float m3, float *x4, float *v4, float m4, float *x5,
        float *dest, float c1, float c2, float c3, float c4, float fQuadSum) const;
    void CheckCollision4a(ZCollisionBox *pCollisionBox);
    void CheckCollision4b(ZCollisionBox *pCollisionBox);
};

typedef char check_crigidbody_size[(sizeof(void *) != 4 || (sizeof(CRigidBody) == 0xf4)) ? 1 : -1];
typedef char check_crigidbody_align[(sizeof(void *) != 4 || (__alignof__(CRigidBody) == 4)) ? 1 : -1];
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct CRigidBodyLayoutCheck {
    typedef char check_crigidbody_id_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_id) == 0x30) ? 1 : -1];
    typedef char check_crigidbody_particles_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_Particles) == 0x34) ? 1 : -1];
    typedef char check_crigidbody_centroid_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_Centroid) == 0x68) ? 1 : -1];
    typedef char check_crigidbody_localcentroid_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_LocalCentroid) == 0x74) ? 1 : -1];
    typedef char check_crigidbody_qmat_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_QMat) == 0x80) ? 1 : -1];
    typedef char check_crigidbody_qpos_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_QPos) == 0xa4) ? 1 : -1];
    typedef char check_crigidbody_vertexreps_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_pVertexReps) == 0xb0) ? 1 : -1];
    typedef char check_crigidbody_numvertices_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_nNumVertices) == 0xb4) ? 1 : -1];
    typedef char check_crigidbody_hitanything_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_pHitAnything) == 0xb8) ? 1 : -1];
    typedef char check_crigidbody_colimaterial_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_iColiMaterialDescId) == 0xbc) ? 1 : -1];
    typedef char check_crigidbody_oldpos_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_OldPos) == 0xc0) ? 1 : -1];
    typedef char check_crigidbody_timeout_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_nTimeOut) == 0xcc) ? 1 : -1];
    typedef char check_crigidbody_stopcount_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_iStopCount) == 0xce) ? 1 : -1];
    typedef char check_crigidbody_weightedspeed_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_fWeightedSpeed) == 0xd0) ? 1 : -1];
    typedef char check_crigidbody_threshold_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_fThreshold) == 0xd4) ? 1 : -1];
    typedef char check_crigidbody_lastnrg_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_fLastNrg) == 0xd8) ? 1 : -1];
    typedef char check_crigidbody_lasthittime_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_fLastHitTime) == 0xdc) ? 1 : -1];
    typedef char check_crigidbody_impactnum_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_iImpactNum) == 0xe0) ? 1 : -1];
    typedef char check_crigidbody_material_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_rMaterial) == 0xe4) ? 1 : -1];
    typedef char check_crigidbody_status_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_Status) == 0xe8) ? 1 : -1];
    typedef char check_crigidbody_elevator_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_rContainingElevator) == 0xec) ? 1 : -1];
    typedef char check_crigidbody_soundevent_offset[(OPENBLOOD_MEMBER_OFFSET(CRigidBody, m_bDoNotAddSoundEvent) == 0xf0) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

typedef void (CRigidBody::*CRigidBodyInit2Method)();
typedef void (CRigidBody::*CRigidBodyUpdateElevatorStateMethod)();

#endif
