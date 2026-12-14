#include "engine/boids/clients/human.h"
#include "common/basic/zvector2.h"
#include "engine/system/abs.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/sqrt.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zmessage.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

int g_lBoidsInfo = 0;

static ZMessageResolver g_msgHitByAWarningDynamicObstacle("PutThisBoidInPassivePushableMode");
static ZMessageResolver g_msgHitByASolidDynamicObstacle("IHaveBeenHitByASolidDynamicObstacle");

// The original inlined the small vector helpers from zmath.h; the recovered
// zmath.h keeps only out-of-line declarations, so their bodies live here.
template <>
void ISerializerStream::Exchange<V2>(const char *name, V2 &data);

static float MoveTarget(ZVector3f &pos, const ZVector3f &tracker, const ZVector3f dest, float maxDistFromTracker, float maxDist);

// 0x00229d20: ZHumanBoid::MovingPointCircleIntersection (416 bytes)
float ZHumanBoid::MovingPointCircleIntersection(ZVector3f p0, ZVector3f d0, ZVector3f p1, ZVector3f d1, float r) {
    ZVector2f A = ZVector2f(p0.x, p0.z) - ZVector2f(p1.x, p1.z);
    ZVector2f B = ZVector2f(d0.x, d0.z) - ZVector2f(d1.x, d1.z);
    float rr = r * r;
    float ADotA = A * A;
    if (ADotA <= rr)
        return 0.0f;
    float a = B * B;
    float b = (2.0f * A) * B;
    float c = ADotA - rr;
    float d = b * b - 4.0f * a * c;
    if (d <= 0.0f)
        return -1.0f;
    d = ZSqrt(d);
    float t1 = (d - b) * 0.5f / a;
    float t2 = (-d - b) * 0.5f / a;
    if (t1 <= t2) {
        if (t1 >= 0.0f)
            return t1;
    }
    if (t2 <= t1) {
        if (t2 >= 0.0f)
            return t2;
    }
    return -1.0f;
}

// 0x00229ec0: ZHumanBoid::ZHumanBoid (608 bytes)
ZHumanBoid::ZHumanBoid(int ID, PF4::ZInterface *pf4, PF4::ZMetaNode *pMetaNode, ZLNKWHANDS *myActor)
    : ZBoid(ID, ZVector3f(0.0f, 0.0f, 0.0f)) {
    m_fSpeedMultiplier = 1.0f;
    m_PathEndsInObstacle = false;
    m_Displacement[0] = 0.0f;
    m_Displacement[1] = 0.0f;
    m_AvoidSide = 0;
    m_pActor = myActor;
    m_PathRemaining = 0.0f;
    m_pMetaNode = pMetaNode;
    m_fEndSpeed = 0.0f;
    m_vEndDir[0] = 0.0f;
    m_vEndDir[1] = 0.0f;
    m_kPosition = ZVector3f(-100.0f + static_cast<float>(rand()) * -20.0f / 2147483648.0f, 0.0f, -10.0f + static_cast<float>(rand()) * 20.0f / 2147483648.0f);
    SetTrackerPosition(m_kPosition);
    m_fMaxSpeed = 170.0f;
    m_fLookAheadDistance = 100.0f;
    m_pkPathfinder = pf4;
    m_ActualSpeed = 0.0f;
    m_eState = ePassivePushable;
    V3 startNormal;
    vset(startNormal, 0.0f, 0.0f, 0.0f);
    m_fPauseMovementAtDistance = -1.0f;
    m_bFollowSubTarget = false;
    m_bSkipTargets = false;
    memset(&m_Targets[0], 0, sizeof(m_Targets));
    V3 pos;
    vset(pos, 0.0f, 0.0f, 0.0f);
    SetTarget(pos, startNormal, 0.0f, true);
    SetTarget(pos, startNormal, 0.0f, true);
}

// 0x0022a120: ZHumanBoid::GetLocomotionInfo (612 bytes)
void ZHumanBoid::GetLocomotionInfo(float &currentSpeed, float *currentDir, float *wantedDir, float &distanceRemaining, float &endSpeed, float *endDir) {
    currentSpeed = 0.0f;
    currentDir[0] = 0.0f;
    currentDir[1] = 0.0f;
    wantedDir[0] = 0.0f;
    wantedDir[1] = 0.0f;
    distanceRemaining = 0.0f;
    endSpeed = 0.0f;
    endDir[0] = 0.0f;
    endDir[1] = 0.0f;
    const float *pPosition = m_kPosition.v;
    const float *pTracker = m_Tracker.v;
    float cx, cy, px, py, d;
    currentSpeed = m_ActualSpeed;
    cx = m_Tracker.x;
    cy = m_Tracker.z;
    px = m_kPosition.x;
    py = m_kPosition.z;
    currentDir[0] = px - cx;
    currentDir[1] = py - cy;
    d = v2len2(currentDir);
    if (0.0f < d) {
        d = 1.0f / ZSqrt(d);
        currentDir[0] *= d;
        currentDir[1] *= d;
    }
    V2 diff;
    if (m_fSpeedMultiplier <= 0.0f || m_eState != eFollowPath) {
        TrackerDirection(diff);
        v2copy(wantedDir, diff);
        v2norm(wantedDir);
        distanceRemaining = v2len(diff);
        endSpeed = 0.0f;
        return;
    }
    TargetDirection(wantedDir);
    if (v2len2(wantedDir) <= 1.0f)
        TrackerDirection(wantedDir);
    v2norm(wantedDir);
    float trackerToBoidDist = vdist2d(pTracker, pPosition);
    if (m_bFollowSubTarget) {
        float boidToSubTargetDist = vdist2d(pPosition, m_SubTarget.v);
        float subTargetToTargetDist = vdist2d(m_SubTarget.v, m_Targets[0].m_vPos);
        distanceRemaining = trackerToBoidDist + boidToSubTargetDist + subTargetToTargetDist + m_Targets[0].m_fRemaining;
    } else {
        float boidToTargetDist = vdist2d(pPosition, m_Targets[0].m_vPos);
        distanceRemaining = trackerToBoidDist + boidToTargetDist + m_Targets[0].m_fRemaining;
    }
    endSpeed = m_fEndSpeed;
    v2copy(endDir, m_vEndDir);
    if (m_fPauseMovementAtDistance >= 0.0f) {
        if (trackerToBoidDist + m_fPauseMovementAtDistance <= distanceRemaining) {
            distanceRemaining = trackerToBoidDist + m_fPauseMovementAtDistance;
            endSpeed = 0.0f;
        }
    }
}

// 0x0022a384: ZHumanBoid::SetTarget (92 bytes)
void ZHumanBoid::SetTarget() {
    m_Targets[0] = m_Targets[1];
    m_bFollowSubTarget = false;
    m_PathEndsInObstacle = false;
}

// 0x0022a3e0: ZHumanBoid::SetTarget (224 bytes)
void ZHumanBoid::SetTarget(float *vPos, float *normal, float fRemaining, bool bEndPoint) {
    m_bFollowSubTarget = false;
    m_PathEndsInObstacle = false;
    m_Targets[0] = m_Targets[1];
    if (bEndPoint)
        m_Mask &= ~eDestinationChanged;
    v3copy(m_Targets[1].m_vPos, vPos);
    m_Targets[1].m_bEndPoint = bEndPoint;
    v3copy(m_Targets[1].m_vNormal, normal);
    m_Targets[1].m_fRemaining = fRemaining;
    m_pkPathfinder->MapLocation(vPos, m_Targets[1].m_Loc);
}

// 0x0022a4c0: ZHumanBoid::TotalRemaining (44 bytes)
float ZHumanBoid::TotalRemaining() const {
    return Remaining() + m_PathRemaining;
}

// 0x0022a4ec: ZHumanBoid::Remaining (140 bytes)
float ZHumanBoid::Remaining() const {
    float remaining = 0.0f;
    if (m_eState == eFollowPath) {
        float distance;
        if (m_bFollowSubTarget) {
            distance = vdist2d(m_Tracker.v, m_SubTarget.v);
            distance += vdist2d(m_SubTarget.v, m_Targets[0].m_vPos);
        } else {
            distance = vdist2d(m_Tracker.v, m_Targets[0].m_vPos);
        }
        remaining = distance + m_Targets[0].m_fRemaining;
    }
    return remaining;
}

// 0x0022a578: ZHumanBoid::BoidRemaining (140 bytes)
float ZHumanBoid::BoidRemaining() const {
    float remaining = 0.0f;
    if (m_eState == eFollowPath) {
        float distance;
        if (m_bFollowSubTarget) {
            distance = vdist2d(m_kPosition.v, m_SubTarget.v);
            distance += vdist2d(m_SubTarget.v, m_Targets[0].m_vPos);
        } else {
            distance = vdist2d(m_kPosition.v, m_Targets[0].m_vPos);
        }
        remaining = distance + m_Targets[0].m_fRemaining;
    }
    return remaining;
}

// 0x0022a604: ZHumanBoid::TargetState (380 bytes)
ETargetState ZHumanBoid::TargetState() {
    float *targetPos = m_Targets[0].m_vPos;
    const float *kPos = m_kPosition.v;
    if (vdist2d(targetPos, kPos) < 1.0f) {
        if (m_Targets[0].m_bEndPoint) {
            if (vdist2d(targetPos, m_Tracker.v) < 1.0f)
                return eReached;
            return eInRoute;
        }
        return eSkipped;
    }
    V3 vDir;
    vDir[1] = 0.0f;
    vDir[0] = targetPos[0] - kPos[0];
    vDir[2] = targetPos[2] - kPos[2];
    float len = vnorm(vDir);
    if (m_Targets[0].m_bEndPoint)
        return eInRoute;
    if (m_pActor->m_pBaseGeom->IsInDrawList()) {
        if (len <= 200.0f && (m_bFollowSubTarget || m_bSkipTargets)) {
            PF4::ZLocation &loc = m_Targets[1].m_Loc;
            if (HasDirectPathToPFLocation(loc))
                return eSkipped;
        }
    }
    m_bSkipTargets = false;
    return eInRoute;
}

// 0x0022a780: MoveTarget (380 bytes)
static float MoveTarget(ZVector3f &pos, const ZVector3f &tracker, const ZVector3f dest, float maxDistFromTracker, float maxDist) {
    ZVector3f vDir = dest - pos;
    vDir.y = 0.0f;
    float dist = vDir.Length();
    float c = 0.0f;
    if (dist <= 0.0f)
        return c;
    vDir *= 1.0f / dist;
    float tx = tracker.x;
    float tz = tracker.z;
    float px = pos.x;
    float py = pos.z;
    float dx = vDir.x;
    float dy = vDir.z;
    float kx = px - tx;
    float ky = py - tz;
    float b = 2.0f * (kx * dx + ky * dy);
    float d = b * b - 4.0f * (kx * kx + ky * ky + -maxDistFromTracker * maxDistFromTracker);
    float t = 0.0f;
    if (d > 0.0f) {
        float root = ZSqrt(d);
        float t1 = (root - b) * 0.5f;
        float t2 = (-root - b) * 0.5f;
        if (t1 > 0.0f)
            t = t1;
        else if (t2 > 0.0f)
            t = t2;
        else
            return c;
        t = dist < t ? dist : t;
        t = maxDist < t ? maxDist : t;
        pos.x = px + dx * t;
        pos.z = py + dy * t;
    }
    return t;
}

// 0x0022a8fc: ZHumanBoid::FollowPath (452 bytes)
void ZHumanBoid::FollowPath(float timestep) {
    ZVector3f dest;
    if (m_bFollowSubTarget)
        dest = m_SubTarget;
    else
        v3copy(dest.v, m_Targets[0].m_vPos);
    float maxDistance = m_fMaxSpeed * m_fSpeedMultiplier * timestep * 2.0f;
    if (m_fPauseMovementAtDistance >= 0.0f)
        maxDistance = maxDistance < m_fPauseMovementAtDistance ? maxDistance : m_fPauseMovementAtDistance;
    float distanceMoved = MoveTarget(m_kPosition, m_Tracker, dest, m_TrackerDist, maxDistance);
    if (m_bFollowSubTarget) {
        if (vdist2d(m_kPosition.v, m_SubTarget.v) < 0.1f) {
            m_bFollowSubTarget = false;
            maxDistance -= distanceMoved;
            v3copy(dest.v, m_Targets[0].m_vPos);
            if (0.0f < maxDistance)
                distanceMoved += MoveTarget(m_kPosition, m_Tracker, dest, m_TrackerDist, maxDistance);
        }
    }
    if (0.0f < m_fPauseMovementAtDistance) {
        m_fPauseMovementAtDistance -= distanceMoved;
        if (m_fPauseMovementAtDistance <= 0.1f)
            m_fPauseMovementAtDistance = 0.0f;
    }
}

// 0x0022aac0: ZHumanBoid::FrameUpdate (448 bytes)
void ZHumanBoid::FrameUpdate(const ZBoidList &kBoids, float fTimeStep) {
    m_Displacement[0] = 0.0f;
    m_Displacement[1] = 0.0f;
    m_Mask &= ~(eBeingPushed | ePushable);
    if (m_eState == ePassivePushable)
        m_Mask |= ePushable;
    if (fTimeStep == 0.0f)
        return;
    if (!m_pMetaNode->GetLocation().Inside())
        return;
    if (m_eState != eFollowPath) {
        m_fLookAheadDistance = 0.0f;
    } else {
        m_fLookAheadDistance = m_fMaxSpeed;
        const float *pPosition = m_kPosition.v;
        float dist = vdist2d(m_Targets[0].m_vPos, pPosition);
        float rem = m_Targets[0].m_fRemaining + dist;
        m_fLookAheadDistance = rem < m_fLookAheadDistance ? rem : m_fLookAheadDistance;
    }
    m_fSpeedMultiplier = 1.0f;
    if (m_fPauseMovementAtDistance == 0.0f)
        m_fSpeedMultiplier = 0.0f;
    if (m_pActor) {
        uint32 dynamicObstacle = AvoidDynamicObstacles();
        if (dynamicObstacle) {
            if (dynamicObstacle & 2)
                m_pActor->SendCommand(m_pActor, g_msgHitByAWarningDynamicObstacle, 0);
            if (dynamicObstacle & 1)
                m_pActor->SendCommand(m_pActor, g_msgHitByASolidDynamicObstacle, 0);
        }
    }
    if (m_eState == eControlled || m_eState == eInActive || m_eState == eHero)
        return;
    if (m_eState != eFollowPath)
        return;
    float fTimeToIntersection = 1.0f;
    AvoidObstacles();
    AvoidBoids(kBoids, fTimeStep, fTimeToIntersection);
    FollowPath(fTimeStep);
}

// 0x0022ac80: ZHumanBoid::Collision (736 bytes)
void ZHumanBoid::Collision(const ZBoidList &kBoids, float timestep) {
    bool bOnScreen = m_pActor->m_pBaseGeom->IsInDrawList();
    static const float radius = 70.0f;
    static const float mpradius = 50.0f;
    PF4::ZInterface::ZResult hitlist[10];
    bool bCollide = m_eState != eSoftObstacle && m_eState != eInActive && bOnScreen && GetWeight() != 0.0f && GetWeight() != 2.0f;
    if (!bCollide)
        return;
    int hits = m_pkPathfinder->FindNodes(m_pMetaNode->GetLocation(), hitlist, 10, 100.0f, -1);
    ZVector2f movePoolAccumulator(0.0f, 0.0f);
    bool mpByWeight2Boid = false;
    for (int i = 0; i < hits; i++) {
        ZBoid *boid = hitlist[i].pNode->m_pBoid;
        if (!boid)
            continue;
        if (boid == this)
            continue;
        if (boid->m_eState == eInActive)
            continue;
        if (boid->m_eState == eSoftObstacle)
            continue;
        ZTRACE("ZHumanBoid::Collision: boid %d in range\n", boid->GetID());
        if (bCollide && boid->GetWeight() != 0.0f) {
            ZVector3f delta;
            delta = GetTrackerPosition() - boid->GetTrackerPosition();
            delta.y = 0.0f;
            float dist = delta.Length();
            if (dist < 0.01f) {
                delta.x = 1.0f;
                delta.y = 0.0f;
                delta.z = 0.0f;
                dist = 1.0f;
            }
            if (dist < mpradius) {
                delta = delta * (1.0f / dist);
                float pushdistance = mpradius - dist;
                float f = 0.5f;
                if (boid->GetWeight() == 2.0f) {
                    f = 1.0f;
                    mpByWeight2Boid = true;
                }
                movePoolAccumulator[0] += delta.x * (pushdistance * f);
                movePoolAccumulator[1] += delta.z * (pushdistance * f);
            }
        }
    }
    if (bCollide) {
        float radiusMax = radius;
        if (mpByWeight2Boid)
            radiusMax = mpradius;
        else
            radiusMax = 25.0f;
        if (radiusMax < movePoolAccumulator.Length())
            movePoolAccumulator.SetLength(radiusMax);
        m_Displacement[0] = movePoolAccumulator[0];
        m_Displacement[1] = movePoolAccumulator[1];
    }
}

// 0x0022af60: ZHumanBoid::AvoidDynamicObstacles (120 bytes)
unsigned int ZHumanBoid::AvoidDynamicObstacles() {
    PF4::ZDynamicObstacle *obstacles[20];
    int hits = m_pkPathfinder->FindObstacles(m_pMetaNode->GetLocation(), obstacles, 20);
    unsigned int obstacleMask = 0;
    while (hits != 0) {
        hits--;
        unsigned int type = obstacles[hits]->m_Type;
        obstacleMask |= type & 1;
        if (type & 2)
            obstacleMask |= 2;
    }
    return obstacleMask;
}

// 0x0022afd8: ZHumanBoid::TeleportPosition (284 bytes)
bool ZHumanBoid::TeleportPosition(const ZVector3f &kPos) {
    bool bRetVal = m_pMetaNode->GetLocation().Inside();
    if (kPos != m_kPosition) {
        ZVector3f *position = &m_kPosition;
        *position = kPos;
        bRetVal = m_pkPathfinder->TeleportNode(m_pMetaNode, m_kPosition.v);
        v3copy(m_kPosition.v, m_pMetaNode->GetPosition());
        ZVector3f *tracker = &m_Tracker;
        *tracker = *position;
    }
    float fRemaining = 0.0f;
    V3 startNormal;
    startNormal[0] = startNormal[1] = startNormal[2] = fRemaining;
    SetTarget(m_kPosition.v, startNormal, fRemaining, true);
    SetTarget(m_kPosition.v, startNormal, fRemaining, true);
    return bRetVal;
}

// 0x0022b0f4: ZHumanBoid::TeleportPositionBoidOnly (228 bytes)
void ZHumanBoid::TeleportPositionBoidOnly(const ZVector3f &kPos) {
    if (kPos != m_kPosition) {
        ZVector3f *position = &m_kPosition;
        *position = kPos;
        m_pkPathfinder->TeleportNode(m_pMetaNode, m_kPosition.v);
        v3copy(m_kPosition.v, m_pMetaNode->GetPosition());
    }
    float fRemaining = 0.0f;
    V3 startNormal;
    startNormal[0] = startNormal[1] = startNormal[2] = fRemaining;
    SetTarget(m_kPosition.v, startNormal, fRemaining, true);
    SetTarget(m_kPosition.v, startNormal, fRemaining, true);
}

// 0x0022b1d8: ZHumanBoid::MovePosition (184 bytes)
void ZHumanBoid::MovePosition(const ZVector3f &kPos) {
    if (kPos != m_kPosition) {
        ZVector3f *position = &m_kPosition;
        ZVector3f *tracker = &m_Tracker;
        *position = kPos;
        *tracker = kPos;
        m_pkPathfinder->MoveNodeConstrained(m_pMetaNode, m_kPosition.v);
        v3copy(m_kPosition.v, m_pMetaNode->GetPosition());
    }
}

// 0x0022b290: ZHumanBoid::TargetDirection (84 bytes)
void ZHumanBoid::TargetDirection(float *dir) const {
    if (m_bFollowSubTarget) {
        dir[0] = m_SubTarget.x;
        dir[1] = m_SubTarget.z;
    } else {
        dir[0] = m_Targets[0].m_vPos[0];
        dir[1] = m_Targets[0].m_vPos[2];
    }
    dir[0] -= m_kPosition.x;
    dir[1] -= m_kPosition.z;
}

// 0x0022b2e4: ZHumanBoid::TrackerDirection (80 bytes)
void ZHumanBoid::TrackerDirection(float *dir) const {
    dir[0] = m_kPosition.x;
    dir[1] = m_kPosition.z;
    float trackerX = m_Tracker.x;
    float trackerZ = m_Tracker.z;
    V2 projectedTracker;
    projectedTracker[0] = trackerX;
    projectedTracker[1] = trackerZ;
    V2 trackerXZ;
    trackerXZ[0] = trackerX;
    trackerXZ[1] = trackerZ;
    v2sub(dir, trackerXZ);
}

// 0x0022b334: ZHumanBoid::TrackerDistance (32 bytes)
float ZHumanBoid::TrackerDistance() const {
    const float *position = m_kPosition.v;
    return vdist2(m_Tracker.v, position);
}

// 0x0022b354: ZHumanBoid::MoveTracker (216 bytes)
void ZHumanBoid::MoveTracker(float speed, float dx, float dy, float fTimeStep) {
    if (fTimeStep <= 0.0f)
        return;
    if (speed == -1.0f) {
        m_Tracker.x += dx;
        m_Tracker.z += dy;
        m_fSpeed = ZSqrt(dx * dx + dy * dy) / fTimeStep;
    } else {
        float cx = m_Tracker.x;
        float cy = m_Tracker.z;
        float px = m_kPosition.x;
        float py = m_kPosition.z;
        float kx = px - cx;
        float ky = py - cy;
        float d = kx * kx + ky * ky;
        if (d > 0.0f) {
            float length = ZSqrt(d);
            float fraction = ZMIN(fTimeStep * speed, length) / length;
            m_Tracker.x = cx + kx * fraction;
            m_Tracker.z = cy + ky * fraction;
            m_fSpeed = fraction * length / fTimeStep;
        } else {
            m_fSpeed = 0.0f;
        }
    }
    m_ActualSpeed = m_fSpeed;
}

// 0x0022b42c: ZHumanBoid::MoveTrackerAndSetSpeed (132 bytes)
void ZHumanBoid::MoveTrackerAndSetSpeed(float dist, float speedAfterMove, float fTimeStep) {
    if (fTimeStep <= 0.0f)
        return;
    float dz = m_kPosition.z - m_Tracker.z;
    float dx = m_kPosition.x - m_Tracker.x;
    float distanceSquared = dx * dx + dz * dz;
    if (distanceSquared > 0.0f) {
        float length = ZSqrt(distanceSquared);
        if (dist > length) {
            dist = length;
        }
        float fraction = dist / length;
        m_Tracker.x += dx * fraction;
        m_Tracker.z += dz * fraction;
        m_ActualSpeed = dist / fTimeStep;
    } else {
        m_ActualSpeed = 0.0f;
    }
    m_fSpeed = speedAfterMove;
}

// 0x0022b4b0: ZHumanBoid::Move (260 bytes)
void ZHumanBoid::Move(const ZBoidList &kBoids, float fTimeStep) {
    if (!m_pMetaNode->GetLocation().Inside())
        return;
    Collision(kBoids, fTimeStep);
    if (m_eState == eHero)
        return;
    m_pkPathfinder->PushOutOfObstacles(m_pMetaNode, 1, m_kPosition.v);
    if (!vIsEqual(m_kPosition.v, m_pMetaNode->GetPosition()))
        m_pkPathfinder->MoveNodeConstrained(m_pMetaNode, m_kPosition.v);
    v3copy(m_kPosition.v, m_pMetaNode->GetPosition());
    m_Tracker.y = m_pMetaNode->GetPosition()[1];
}

// 0x0022b5b4: ZHumanBoid::AvoidObstacles (592 bytes)
void ZHumanBoid::AvoidObstacles() {
    if (!m_pkPathfinder->HasObstacles())
        return;
    ZVector3f vAcceleration(0.0f, 0.0f, 0.0f);
    if (m_eState != eFollowPath)
        return;
    V3 wallP[2];
    V2 Target;
    V2 targetDelta;
    Target[0] = m_Targets[0].m_vPos[0];
    Target[1] = m_Targets[0].m_vPos[2];
    targetDelta[0] = Target[0] - m_pMetaNode->GetPosition()[0];
    targetDelta[1] = Target[1] - m_pMetaNode->GetPosition()[2];
    float targetDist = v2len(targetDelta);
    V3 EvadePoint;
    vset(EvadePoint, 0.0f, 0.0f, 0.0f);
    bool bHitWall;
    float distanceToIntersection = m_pkPathfinder->FindWallIntersection(
        m_pMetaNode->GetLocation(), Target, targetDist, wallP, EvadePoint,
        bHitWall, 0, false, false);
    if (!bHitWall && 0.0f < distanceToIntersection && distanceToIntersection < targetDist + 1.0f
        && distanceToIntersection < 400.0f) {
        PF4::ZDynamicObstacle *obstacles[1];
        if (m_pkPathfinder->FindObstacles(m_Targets[0].m_Loc, obstacles, 1) > 0)
            m_PathEndsInObstacle = true;
    }
    if (m_PathEndsInObstacle)
        return;
    if (!bHitWall && 10.0f < distanceToIntersection && distanceToIntersection < targetDist + 1.0f) {
        V2 relativePos;
        relativePos[0] = EvadePoint[0] - m_kPosition.x;
        relativePos[1] = EvadePoint[2] - m_kPosition.z;
        bool bClear = HasDirectPathToRelativePos(relativePos, true);
        bool bBlocked = HasDirectPathToRelativePos(relativePos, false);
        if (bClear && bBlocked) {
            m_SubTarget = EvadePoint;
            m_bFollowSubTarget = true;
        } else {
            m_PathEndsInObstacle = true;
        }
    }
}

// 0x0022b804: ZHumanBoid::AvoidBoids (3640 bytes)
ZVector3f ZHumanBoid::AvoidBoids(const ZBoidList &kBoids, float timestep, float &fGlobalTimeToIntersection) {
    ZVector3f vAcceleration(0.0f, 0.0f, 0.0f);
    if (m_eState != eFollowPath)
        return vAcceleration;
    if (m_fLookAheadDistance == 0.0f)
        return vAcceleration;
    float targetdist = vdist2d(m_Targets[0].m_vPos, m_kPosition.v);
    ZVector3f cane;
    if (m_bFollowSubTarget)
        vsub(cane.v, m_SubTarget.v, m_kPosition.v);
    else
        vsub(cane.v, m_Targets[0].m_vPos, m_kPosition.v);
    cane[1] = 0.0f;
    m_fLookAheadDistance = cane.Length();
    if (m_fLookAheadDistance == 0.0f)
        return vAcceleration;
    float fMaxLookAhead = m_fMaxSpeed * 0.6f < 150.0f ? 150.0f : m_fMaxSpeed * 0.6f;
    vsetlen(cane.v, m_fLookAheadDistance = m_fLookAheadDistance < fMaxLookAhead ? m_fLookAheadDistance : fMaxLookAhead);
    PF4::ZInterface::ZResult hitlist[15];
    int hits = m_pkPathfinder->FindNodes(m_pMetaNode->GetLocation(), hitlist, 15, m_fLookAheadDistance + 100.0f, -1);
    if (hits < 2) {
        m_AvoidSide = 0;
        return vAcceleration;
    }
    V3 left;
    left[0] = -cane[2];
    left[1] = 0.0f;
    left[2] = cane[0];
    vnorm(left);
    if (m_fSpeedMultiplier == 0.0f)
        return vAcceleration;
    int nRetries = 1;
    while (nRetries-- > 0) {
    }
    ZVector3f bound[2];
    bool boundSet = false;
    bool boundBlocked[2] = { false, false };
    for (int i = 0; i < hits; i++) {
        ZHumanBoid *boid = static_cast<ZHumanBoid *>(hitlist[i].pNode->m_pBoid);
        if (!boid)
            continue;
        if (boid == this)
            continue;
        if (boid->m_eState == eInActive)
            continue;
        m_bSkipTargets = true;
        ZVector3f vDelta = m_kPosition - boid->m_kPosition;
        float fDistance = vDelta.Length();
        static const float MIN_BOID_DISTANCE = 70.5f;
        if (m_Targets[0].m_bEndPoint) {
            if (!boid)
                continue;
            if (boid == this)
                continue;
            float dist = vdist(m_Targets[0].m_vPos, boid->m_kPosition.v);
            if (dist < 80.0f)
                continue;
        }
        if (fDistance < 0.0001220703125f) {
            vDelta = ZVector3f(-100.0f + static_cast<float>(rand()) * 200.0f / 2147483648.0f, 0.0f, -100.0f + static_cast<float>(rand()) * 200.0f / 2147483648.0f);
            vAcceleration = ZVector3f(-10.0f + static_cast<float>(rand()) * 20.0f / 2147483648.0f, 0.0f, -10.0f + static_cast<float>(rand()) * 20.0f / 2147483648.0f);
            return vAcceleration;
        }
        if (fDistance <= 70.0f) {
            if (boid->m_eState == eFollowPath && boid->m_fSpeed > 0.0f && boid->m_fSpeedMultiplier > 0.0f) {
                V2 d1;
                V2 d2;
                TargetDirection(d1);
                boid->TargetDirection(d2);
                if (v2dot(d1, d2) > 0.0f) {
                    v2add(d1, d2);
                    if (m_kPosition[0] * d1[0] + m_kPosition[2] * d1[1] < boid->m_kPosition[0] * d1[0] + boid->m_kPosition[2] * d1[1]) {
                        m_fSpeedMultiplier = 0.0f;
                        return vAcceleration;
                    }
                }
            }
        }
        if (fDistance > MIN_BOID_DISTANCE) {
            ZVector3f othervel;
            if (boid->m_eState == eFollowPath && boid->m_fSpeedMultiplier > 0.0f) {
                if (boid->m_bFollowSubTarget)
                    vsub(othervel.v, boid->m_SubTarget.v, boid->m_kPosition.v);
                else
                    vsub(othervel.v, boid->m_Targets[0].m_vPos, boid->m_kPosition.v);
                othervel[1] = 0.0f;
                vsetlen(othervel.v, boid->m_fMaxSpeed);
            } else {
                othervel = ZVector3f(0.0f, 0.0f, 0.0f);
            }
            float fIntersectionTime = MovingPointCircleIntersection(m_kPosition, cane, boid->m_kPosition, othervel, 70.0f);
            if (fIntersectionTime == -1.0f)
                continue;
            float intersectionDistance = cane.Length() * fIntersectionTime;
            if (fGlobalTimeToIntersection < fIntersectionTime)
                continue;
            fGlobalTimeToIntersection = fIntersectionTime;
            if (intersectionDistance + 5.0f < m_fLookAheadDistance) {
                V3 dp1;
                V3 dp2;
                V3 vPos2;
                vaddscalar(vPos2, boid->m_kPosition.v, othervel.v, fIntersectionTime);
                V3 vAxe1 = { vPos2[0] - m_kPosition[0], 0.0f, vPos2[2] - m_kPosition[2] };
                float x = vnorm(vAxe1);
                if (x < MIN_BOID_DISTANCE)
                    continue;
                V3 vAxe2 = { -vAxe1[2], 0.0f, vAxe1[0] };
                float h = ZSqrt(x * x - 4900.0f) * 70.0f / x;
                float fCenterDist = ZSqrt(4900.0f - h * h);
                h = x * h * 0.6f / (x - fCenterDist);
                float forwardDist = x * 0.5f;
                forwardDist = fclamp(forwardDist, vAxe2[1], 100.0f);
                static const float cutAtLen = 120.0f;
                float len2 = forwardDist * forwardDist + h * h;
                if (len2 > cutAtLen * cutAtLen) {
                    float factor = cutAtLen / ZSqrt(len2);
                    forwardDist *= factor;
                    h *= factor;
                }
                V3 pos;
                v3copy(pos, m_kPosition.v);
                vaddscalar(dp1, pos, vAxe2, h);
                vaddscalar(dp2, pos, vAxe2, -h);
                vaddscalar(dp1, vAxe1, forwardDist);
                vaddscalar(dp2, vAxe1, forwardDist);
                if (!boundSet) {
                    ZVector3f toTarget0;
                    vsub(toTarget0.v, m_Targets[0].m_vPos, m_kPosition.v);
                    boundSet = true;
                    v3copy(bound[0].v, dp1);
                    v3copy(bound[1].v, dp2);
                    if (vIsZero(toTarget0.v))
                        zmath::vset(toTarget0.v, 0.0f, 1.0f, 0.0f);
                    else
                        vnorm(toTarget0.v);
                    if ((bound[0] - m_kPosition).Normalize() * toTarget0 <= 0.15f)
                        boundBlocked[0] = true;
                    if ((bound[1] - m_kPosition).Normalize() * toTarget0 <= 0.15f)
                        boundBlocked[1] = true;
                    V3 lineDir;
                    vsub(lineDir, m_Targets[0].m_vPos, m_kPosition.v);
                    vnorm(lineDir);
                    float pathDist = PointLineDist(m_kPosition.v, lineDir, vPos2);
                    if (!boundBlocked[0]) {
                        vsub(lineDir, bound[0].v, m_kPosition.v);
                        vnorm(lineDir);
                        float bound0Dist = PointLineDist(m_kPosition.v, lineDir, vPos2);
                        if (bound0Dist < pathDist)
                            boundBlocked[0] = true;
                    }
                    if (!boundBlocked[1]) {
                        vsub(lineDir, bound[1].v, m_kPosition.v);
                        vnorm(lineDir);
                        float bound1Dist = PointLineDist(m_kPosition.v, lineDir, vPos2);
                        if (bound1Dist < pathDist)
                            boundBlocked[1] = true;
                    }
                }
            }
        }
    }
    if (boundSet) {
        bool bHitWall[2] = { false, false };
        int b;
        for (b = 0; b < 2; b++) {
            if (boundBlocked[b])
                continue;
            V2 target;
            V3 unusedV3[2];
            target[0] = bound[b][0];
            target[1] = bound[b][2];
            float len = vdist2d(m_kPosition.v, bound[b].v);
            float distanceToIntersection = m_pkPathfinder->FindWallIntersection(m_pMetaNode->GetLocation(), target, len, unusedV3, unusedV3[0], bHitWall[b], 0, false, false);
            if (distanceToIntersection != -1.0f && distanceToIntersection < 30.0f) {
                bHitWall[b] = true;
            } else {
                if (bHitWall[b] || (distanceToIntersection != -1.0f && distanceToIntersection < len)) {
                    float x = m_pMetaNode->GetPosition()[0];
                    float z = m_pMetaNode->GetPosition()[2];
                    float f = (distanceToIntersection - 1.0f) / len;
                    bHitWall[b] = false;
                    bound[b][0] = x + (bound[b][0] - x) * f;
                    bound[b][2] = z + (bound[b][2] - z) * f;
                    target[0] = bound[b][0];
                    target[1] = bound[b][2];
                }
                len = vdist2d(m_Targets[0].m_vPos, bound[b].v);
                distanceToIntersection = m_pkPathfinder->FindWallIntersection(m_Targets[0].m_Loc, target, len - 1.0f, unusedV3, unusedV3[0], bHitWall[b], 0, false, false);
                if (distanceToIntersection != -1.0f && distanceToIntersection < len)
                    bHitWall[b] = true;
            }
        }
        boundBlocked[0] |= bHitWall[0];
        boundBlocked[1] |= bHitWall[1];
        float dist1 = vdist2d(m_kPosition.v, &bound[0][0]) + vdist2d(&bound[0][0], m_Targets[0].m_vPos);
        float dist2 = vdist2d(m_kPosition.v, &bound[1][0]) + vdist2d(&bound[1][0], m_Targets[0].m_vPos);
        if (targetdist * 2.0f < dist1)
            boundBlocked[0] = true;
        if (targetdist * 2.0f < dist2)
            boundBlocked[1] = true;
        if (boundBlocked[0] && boundBlocked[1]) {
            m_bFollowSubTarget = false;
            return vAcceleration;
        }
        if (boundBlocked[0])
            m_AvoidSide = 1;
        else if (boundBlocked[1])
            m_AvoidSide = -1;
        else if (dist1 < dist2)
            m_AvoidSide = -1;
        else
            m_AvoidSide = 1;
        if (m_AvoidSide == 1) {
            m_SubTarget = bound[1];
            m_bFollowSubTarget = true;
        } else if (m_AvoidSide == -1) {
            m_SubTarget = bound[0];
            m_bFollowSubTarget = true;
        }
    }
    return vAcceleration;
}

// 0x0022c63c: ZHumanBoid::HasDirectPathToPFLocation (364 bytes)
bool ZHumanBoid::HasDirectPathToPFLocation(const PF4::ZLocation targetLocation) const {
    V3 vDir;
    vDir[1] = 0.0f;
    vDir[0] = targetLocation.m_vPos[0] - m_kPosition.x;
    vDir[2] = targetLocation.m_vPos[2] - m_kPosition.z;
    float len = vnorm(vDir) - 0.1f;
    V2 target;
    target[0] = targetLocation.m_vPos[0];
    target[1] = targetLocation.m_vPos[2];
    V3 unusedV3[2];
    bool bHitWall;
    PF4::ZLocation endLocation;
    float distanceToIntersection = m_pkPathfinder->FindWallIntersection(
        m_pMetaNode->GetLocation(), target, len, unusedV3, unusedV3[0],
        bHitWall, &endLocation, false, false);
    if (!bHitWall || distanceToIntersection < 0.0f || len < distanceToIntersection) {
        float targetHeight = m_pkPathfinder->ComponentHeight(targetLocation.Component(), targetLocation.m_vPos[0], targetLocation.m_vPos[2]);
        return ZAbs(endLocation.m_vPos[1] - targetHeight) < 1.0f;
    }
    return false;
}

// 0x0022c7a8: ZHumanBoid::HasDirectPathToRelativePos (240 bytes)
bool ZHumanBoid::HasDirectPathToRelativePos(float *relativePos, bool ignoreObstacles) const {
    V3 direction;
    direction[0] = relativePos[0];
    direction[1] = 0.0f;
    direction[2] = relativePos[1];
    float distance = vnorm(direction) - 0.1f;
    V2 endPoint;
    endPoint[0] = m_pMetaNode->GetPosition()[0] + relativePos[0];
    endPoint[1] = m_pMetaNode->GetPosition()[2] + relativePos[1];
    V3 hitLine[2];
    bool hitObstacle;
    float intersection = m_pkPathfinder->FindWallIntersection(
        m_pMetaNode->GetLocation(), endPoint, distance, hitLine, hitLine[0],
        hitObstacle, 0, false, ignoreObstacles);
    if (!hitObstacle || intersection < 0.0f || distance < intersection) {
        return true;
    }
    return false;
}

// 0x0022c898: ZHumanBoid::Draw (8 bytes)
void ZHumanBoid::Draw() {}

// 0x0022c8a0: ZHumanBoid::LoadSave (364 bytes)
void ZHumanBoid::LoadSave(ISerializerStream &stream, bool isSaving) {
    ZBoid::LoadSave(stream, isSaving);
    stream.Exchange("m_ActualSpeed", m_ActualSpeed);
    stream.Exchange("m_fMaxSpeed", m_fMaxSpeed);
    stream.Exchange("m_PathRemaining", m_PathRemaining);
    stream.Exchange("m_fSpeedMultiplier", m_fSpeedMultiplier);
    stream.Exchange("m_fEndSpeed", m_fEndSpeed);
    stream.Exchange("m_vEndDir", m_vEndDir);
    bool boolVal = m_PathEndsInObstacle;
    stream.Exchange("m_PathEndsInObstacle", boolVal);
    m_PathEndsInObstacle = boolVal;
    stream.Exchange("m_fPauseMovementAtDistance", m_fPauseMovementAtDistance);
    if (!isSaving) {
        float fRemaining = 0.0f;
        V3 startNormal;
        startNormal[0] = startNormal[1] = startNormal[2] = fRemaining;
        SetTarget(m_kPosition.v, startNormal, fRemaining, true);
        SetTarget(m_kPosition.v, startNormal, fRemaining, true);
    }
}

// 0x0022ca0c: ZHumanBoid::LoadSaveSubTarget (128 bytes)
void ZHumanBoid::LoadSaveSubTarget(ISerializerStream &stream, bool isSaving) {
    bool booltype = m_bFollowSubTarget;
    stream.Exchange("m_bFollowSubTarget", booltype);
    m_bFollowSubTarget = booltype;
    stream.ExchangeArray("m_SubTarget", m_SubTarget.v, 3);
}

// 0x0022ca8c: __static_initialization_and_destruction_0 (200 bytes)

// 0x0022cb54: global constructors keyed to g_lBoidsInfo (28 bytes)

// 0x0022cb70: global destructors keyed to g_lBoidsInfo (28 bytes)

template <>
void ISerializerStream::ExchangeArray<float>(ZToken token, float *address, uint32 amount);

// 0x0044e97c: ISerializerStream::Exchange<float [2]> (76 bytes)
template <>
void ISerializerStream::Exchange<V2>(const char *name, V2 &data) {
    ZToken token;
    token = GetToken(name);
    ExchangeArray(token, data, 2);
}

// 0x0044e9c8: ZHumanBoid::SetSpeed (12 bytes)
void ZHumanBoid::SetSpeed(float newSpeed) {
    m_fSpeed = newSpeed;
    m_ActualSpeed = newSpeed;
}

