#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3BOID_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3BOID_H

#include "openblood/engine_types.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/zstdlib/zmath.h"

class ZLIST;
class ZGROUP;
class ZGEOM;
class ZGEOMCLASSINFO;
struct SHitInfo;

enum BOIDSTATE {
    BOIDSTATE_DEAD = 0,
    BOIDSTATE_ALIVE = 1,
    BOIDSTATE_FORCE_DWORD = 2147483647
};

class ZHM3Boid : public ZIKLNKOBJ {
public:
    ZHM3Boid(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3Boid();
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZPropertyInfo Info;
    static ZMessageResolver msgProjectileHit;
    static ZMessageResolver msgSound;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;

    void ClassInit();
    void ClassInit2();
    int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void ProcessProjectileHit(SHitInfo *pHitInfo);
    void ClassFrameUpdate();
    bool PostLoad(ISerializerStream &stream);
    void PostSave(ISerializerStream &stream);
    void LoadSave(ISerializerStream &stream);
    void Truncate(float *v, float min, float max);
    void UpdatePosVel(float *pos, float *vel, float *force, float time);
    void UpdateLocalSpace(float *mat, float *facing, float *force);
    bool IsVisible(float *pos);
    float IsVisibleV(float *v);
    BOIDSTATE GetBoidState() { return m_eBoidState; }
    void DisableBoid();
    void ResetSpeed();
    void SetMinMaxForce(float minForce, float maxForce);
    void SetMinMaxSpeed(float minSpeed, float maxSpeed);
    float GetDistanceFromBoneToObject(int bone, REF rObj);
    virtual void SetPos(float x, float y, float z);
    void SetForceConstraint(float x, float y, float z);
    virtual void SetUpVector(float x, float y, float z);
    void SetVisionRangeAndAngle(float range, float angle);
    void ApplyConstantForce(float x, float y, float z, bool onOff);
    void EnableBanking(bool bOnOff);
    virtual void ShootIntoGround();
    void UpdateLocalSpace(bool bOnOff);
    void SetDragTarget(REF rTarget, int boneNr, float *offset);
    void ReleaseDragTarget(bool bDisable);
    void UpdateDrag();
    void DisableAllBehaviors();
    void EnableSeparation(float sepDist, int priority);
    void EnableCohesion(int priority);
    void EnableAllignment(int priority);
    void EnableWander2D(float dtheta, float radius, float offsetX, float offsetZ, int priority);
    void EnableFlee(REF rTarget, float threshold, int priority);
    void EnableFall(float x, float y, float z, int priority);
    void EnableStayInBox(REF rBox, int priority);
    void EnableFollowWaypoints(REF rWpList, float switchDist, int mode, int priority);
    void EnableSeek(REF rTarget, float *pos, int priority);
    void EnableStayInSphere(REF rSphere, float radius, int priority);
    void EnableStayInSphere(const float *Sphere, float radius, int priority);
    bool Separation(float *force);
    bool Allignment(float *force);
    bool Cohesion(float *force);
    bool Flocking(float *force);
    void Wander2D(float *force);
    void Flee(float *force);
    bool Fall(float *force);
    bool StayInBox(float *force);
    void GetWayPointPos(ZGEOM *pWaypoint, float *pos);
    void FollowWaypoints(float *force);
    void SeekPoint(float *force, float *mat, float *pos);
    void Seek(float *force);
    bool StayInSphere(float *force);

    float m_fSpeed;                              // 0x17c
    float m_fMinSpeed;                           // 0x180
    float m_fMaxSpeed;                           // 0x184
    float m_fMinForce;                           // 0x188
    float m_fMaxForce;                           // 0x18c
    float m_fMass;                               // 0x190
    REF m_rBoidList;                             // 0x194
    AUDIOREF m_rSoundSet;                        // 0x198
    ZLIST *m_pBoidList;                          // 0x19c
    ZGROUP *m_pGroup;                            // 0x1a0
    BOIDSTATE m_eBoidState;                      // 0x1a4
    V3 m_vPos;                                   // 0x1a8
    V3 m_vOldPos;                                // 0x1b4
    M33 m_mMat;                                  // 0x1c0
    float m_fSize;                               // 0x1e4
    V3 m_vVelocity;                              // 0x1e8
    V3 m_vFacing;                                // 0x1f4
    V3 m_vForce;                                 // 0x200
    V3 m_vOldForce;                              // 0x20c
    V3 m_vForceConstraint;                       // 0x218
    V3 m_vConstForce;                            // 0x224
    V3 m_vBankingGoal;                           // 0x230
    float m_fVisionRange;                        // 0x23c
    float m_fVisionAngle;                        // 0x240
    float m_fCosVisionAngle;                     // 0x244
    union {
        int32 mask;
        struct {
            bool m_bFleeEnabled : 1;
            bool m_bWander2DEnabled : 1;
            bool m_bSeparationEnabled : 1;
            bool m_bCohesionEnabled : 1;
            bool m_bAllignmentEnabled : 1;
            bool m_bFallEnabled : 1;
            bool m_bStayInBoxEnabled : 1;
            bool m_bFollowWaypointsEnabled : 1;
            bool m_bSeekEnabled : 1;
            bool m_bStayInSphereEnabled : 1;
            bool m_bStayOutsideSphereEnabled : 1;
            bool m_bAvoidPlaneEnabled : 1;
            bool m_bAllignUpEnabled : 1;
            bool m_bAvoidActorEnabled : 1;
            bool m_bCollisionAvoidanceEnabled : 1;
            bool m_bAffectedByForce : 1;
            bool m_bBankingEnabled : 1;
            uint8 m_iActiveBehaviors : 5;
            bool m_bUpdateLocalSpace : 1;
            bool m_bReleaseDragTarget : 1;
            bool m_bDisableRagdoll : 1;
        };
    };                                           // 0x248
    float m_fFleeThreshold;                      // 0x24c
    ZGEOM *m_pFleeTarget;                        // 0x250
    float m_fTheta;                              // 0x254
    float m_fDTheta;                             // 0x258
    float m_fWanderRadius;                       // 0x25c
    float m_fWanderOffsetZ;                      // 0x260
    float m_fWanderOffsetX;                      // 0x264
    float m_fSeparationDistance;                 // 0x268
    V3 m_vGravity;                               // 0x26c
    ZGEOM *m_pBox;                               // 0x278
    V3 m_vBoxSize;                               // 0x27c
    V3 m_vWallMemory;                            // 0x288
    uint8 m_iWallDecay;                          // 0x294
    unsigned char unknown_295[3];
    M33 m_mBoxMat;                               // 0x298
    ZLIST *m_pWpList;                            // 0x2bc
    ZGEOM *m_pTargetWp;                          // 0x2c0
    V3 m_vWPPos;                                 // 0x2c4
    float m_fSwitchDist;                         // 0x2d0
    uint8 m_iMode;                               // 0x2d4
    uint8 m_iCurrentIndx;                        // 0x2d5
    int8 m_iPathIncrementor;                     // 0x2d6
    uint8 m_iNrOfWps;                            // 0x2d7
    ZGEOM *m_pSeekTarget;                        // 0x2d8
    V3 m_vSeekPos;                               // 0x2dc
    ZGEOM *m_pSphere;                            // 0x2e8
    V3 m_vSpherePos;                             // 0x2ec
    float m_fRadius;                             // 0x2f8
    V3 m_vSphereMemory;                          // 0x2fc
    ZIKLNKOBJ *m_pDragTarget;                    // 0x308
    V3 m_vDragOffset;                            // 0x30c
    uint8 m_iDragBone;                           // 0x318
    unsigned char unknown_319[3];
    uint32 m_iSequenceNumber;                    // 0x31c
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zhm3boid_size[(sizeof(ZHM3Boid) == 0x320) ? 1 : -1];
typedef char check_zhm3boid_align[(__alignof__(ZHM3Boid) == 4) ? 1 : -1];
typedef char check_zhm3boid_boidstate_offset[(static_cast<unsigned int>((char *)&((ZHM3Boid *)0)->m_eBoidState - (char *)0) == 0x1a4) ? 1 : -1];
typedef char check_zhm3boid_behaviors_offset[(static_cast<unsigned int>((char *)&((ZHM3Boid *)0)->mask - (char *)0) == 0x248) ? 1 : -1];
#endif

#endif
