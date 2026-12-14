#ifndef OPENBLOOD_INCLUDE_ENGINE_BOIDS_CLIENTS_HUMAN_H
#define OPENBLOOD_INCLUDE_ENGINE_BOIDS_CLIENTS_HUMAN_H

#include "engine/boids/boid.h"
#include "engine/pathfinder4/pf4interface.h"
#include "openblood/engine_types.h"

enum ETargetState {
    eUnreachable = 0,
    eReached = 1,
    eSkipped = 2,
    eInRoute = 3
};

struct ZTarget {
    V3 m_vPos;
    V3 m_vNormal;
    bool m_bEndPoint;
    float m_fRemaining;
    PF4::ZLocation m_Loc;
};

class ZHumanBoid : public ZBoid {
public:
    ZHumanBoid(int ID, PF4::ZInterface *pf4, PF4::ZMetaNode *pMetaNode, ZLNKWHANDS *myActor);
    void Draw();
    void SetSpeed(float newSpeed);
    void SetTarget();
    void SetTarget(float *vPos, float *normal, float fRemaining, bool bEndPoint);
    void GetLocomotionInfo(float &currentSpeed, float *currentDir, float *wantedDir, float &distanceRemaining, float &endSpeed, float *endDir);
    float MovingPointCircleIntersection(ZVector3f p0, ZVector3f d0, ZVector3f p1, ZVector3f d1, float r);
    void FrameUpdate(const ZBoidList &kBoids, float fTimeStep);
    void FollowPath(float timestep);
    void Move(const ZBoidList &kBoids, float fTimeStep);
    void Collision(const ZBoidList &kBoids, float timestep);
    void AvoidObstacles();
    unsigned int AvoidDynamicObstacles();
    virtual ZVector3f AvoidBoids(const ZBoidList &kBoids, float timestep, float &fGlobalTimeToIntersection);
    ETargetState TargetState();
    void TargetDirection(float *dir) const;
    void TrackerDirection(float *dir) const;
    float TrackerDistance() const;
    float BoidRemaining() const;
    float Remaining() const;
    float TotalRemaining() const;
    bool TeleportPosition(const ZVector3f &kPos);
    void TeleportPositionBoidOnly(const ZVector3f &kPos);
    void MovePosition(const ZVector3f &kPos);
    void MoveTracker(float speed, float dx, float dy, float fTimeStep);
    void MoveTrackerAndSetSpeed(float dist, float speedAfterMove, float fTimeStep);
    bool HasDirectPathToRelativePos(float *relativePos, bool ignoreObstacles) const;
    bool HasDirectPathToPFLocation(const PF4::ZLocation targetLocation) const;
    void LoadSave(ISerializerStream &stream, bool isSaving);
    virtual void LoadSaveSubTarget(ISerializerStream &stream, bool isSaving);

    void SetPathRemaining(float remaining) { m_PathRemaining = remaining; }
    void SetMaxSpeed(float maxSpeed) { m_fMaxSpeed = maxSpeed; }
    float GetMaxSpeed() { return m_fMaxSpeed; }
    EBoidState GetMode() const { return m_eState; }
    void SetMode(EBoidState eMode) { m_eState = eMode; }
    float GetSpeedMultiplier() const { return m_fSpeedMultiplier; }
    bool IsFollowingSubTarget() const { return m_bFollowSubTarget; }
    bool PathEndsInObstacle() const { return m_PathEndsInObstacle; }
    float GetEndSpeed() const { return m_fEndSpeed; }
    void SetPauseMovementAtDistance(float fDistance) { m_fPauseMovementAtDistance = fDistance; }
    void UnpauseMovement() { m_fPauseMovementAtDistance = -1.0f; }
    bool IsMovementPausing() const { return m_fPauseMovementAtDistance >= 0.0f; }
    bool IsMovementPaused() const { return IsMovementPausing() && m_ActualSpeed <= 0.0f; }

    ZTarget m_Targets[2];
    V2 m_Displacement;
    float m_ActualSpeed;
    float m_fMaxSpeed;
    float m_fLookAheadDistance;
    PF4::ZInterface *m_pkPathfinder;
    float m_PathRemaining;
    ZVector3f m_SubTarget;
    float m_fSpeedMultiplier;
    float m_fEndSpeed;
    V2 m_vEndDir;
    float m_fRemaining;
    float m_fPauseMovementAtDistance;
    bool m_bFollowSubTarget : 1;
    bool m_bSkipTargets : 1;
    bool m_PathEndsInObstacle : 1;
    int8 m_AvoidSide;
    unsigned char unknown_0ea[0x2];
};

typedef char check_ztarget_size[(sizeof(ZTarget) == 0x34) ? 1 : -1];
typedef char check_zhumanboid_size[(sizeof(void *) != 4 || (sizeof(ZHumanBoid) == 0xec)) ? 1 : -1];
typedef char check_zhumanboid_align[(sizeof(void *) != 4 || (__alignof__(ZHumanBoid) == 4)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zhumanboid_targets_offset[((unsigned int)&(((ZHumanBoid *)0)->m_Targets) == 0x40) ? 1 : -1];
typedef char check_zhumanboid_displacement_offset[((unsigned int)&(((ZHumanBoid *)0)->m_Displacement) == 0xa8) ? 1 : -1];
typedef char check_zhumanboid_actualspeed_offset[((unsigned int)&(((ZHumanBoid *)0)->m_ActualSpeed) == 0xb0) ? 1 : -1];
typedef char check_zhumanboid_pathremaining_offset[((unsigned int)&(((ZHumanBoid *)0)->m_PathRemaining) == 0xc0) ? 1 : -1];
typedef char check_zhumanboid_subtarget_offset[((unsigned int)&(((ZHumanBoid *)0)->m_SubTarget) == 0xc4) ? 1 : -1];
typedef char check_zhumanboid_remaining_offset[((unsigned int)&(((ZHumanBoid *)0)->m_fRemaining) == 0xe0) ? 1 : -1];
typedef char check_zhumanboid_avoidside_offset[((unsigned int)&(((ZHumanBoid *)0)->m_AvoidSide) == 0xe9) ? 1 : -1];
#endif

#endif
