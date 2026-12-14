#ifndef OPENBLOOD_INCLUDE_ENGINE_BOIDS_BOID_H
#define OPENBLOOD_INCLUDE_ENGINE_BOIDS_BOID_H

#include "common/basic/zvector3.h"

class ZLNKWHANDS;
class ISerializerStream;

namespace PF4 {
struct ZMetaNode;
}

namespace std {
template <class T>
class allocator;
template <class T, class Alloc>
class vector;
}

typedef std::vector<class ZBoid *, std::allocator<class ZBoid *> > ZBoidList;

enum EBoidState {
    eFollowPath = 0,
    eControlled = 1,
    eSoftObstacle = 2,
    eHardObstacle = 3,
    ePassivePushable = 4,
    eInActive = 5,
    eHero = 6
};

class ZBoid {
public:
    enum EMask {
        eBlockableMask = 1,
        eDestinationChanged = 2,
        eBeingPushed = 4,
        ePushable = 8,
        ePusher = 16
    };

    ZBoid(int iID, ZVector3f kPos);
    void SetPositionAndSpeed(const ZVector3f &kPos, float fTimeStep);
    virtual void FrameUpdate(const ZBoidList &pkBoids, float fTimeStep);
    virtual void Draw();
    virtual float GetSpeed();
    virtual void Move(const ZBoidList &pkBoids, float fTimeStep);
    virtual ZVector3f AvoidBoids(const ZBoidList &pkBoids, float timestep);
    virtual ZVector3f HardAvoidBoids(const ZBoidList &pkBoids, float timestep);
    virtual void MovePosition(const ZVector3f &kPos);
    virtual bool TeleportPosition(const ZVector3f &kPos);
    virtual void SetSpeed(float newSpeed);
    virtual void LoadSave(ISerializerStream &stream, bool isSaving);

    const ZVector3f &GetPosition() const { return m_kPosition; }
    const ZVector3f &GetTrackerPosition() const { return m_Tracker; }
    void SetTrackerPosition(const ZVector3f &kPos) { m_Tracker = kPos; }
    int GetID() const { return m_iID; }
    float GetPushRadius() { return m_PushRadius; }
    void SetWeight(float weight) { m_Weight = weight; }
    float GetWeight() { return m_Weight; }

    EBoidState m_eState;
    float m_fSpeed;
    float m_TrackerDist;
    ZLNKWHANDS *m_pActor;
    int m_Mask;
    PF4::ZMetaNode *m_pMetaNode;
    ZVector3f m_kPosition;
    ZVector3f m_Tracker;
    float m_Weight;
    float m_PushRadius;
    int m_iID;
};

typedef char check_zboid_size[(sizeof(void *) != 4 || (sizeof(ZBoid) == 0x40)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zboid_state_offset[((unsigned int)&(((ZBoid *)0)->m_eState) == 0x4) ? 1 : -1];
typedef char check_zboid_speed_offset[((unsigned int)&(((ZBoid *)0)->m_fSpeed) == 0x8) ? 1 : -1];
typedef char check_zboid_position_offset[((unsigned int)&(((ZBoid *)0)->m_kPosition) == 0x1c) ? 1 : -1];
typedef char check_zboid_tracker_offset[((unsigned int)&(((ZBoid *)0)->m_Tracker) == 0x28) ? 1 : -1];
typedef char check_zboid_weight_offset[((unsigned int)&(((ZBoid *)0)->m_Weight) == 0x34) ? 1 : -1];
typedef char check_zboid_id_offset[((unsigned int)&(((ZBoid *)0)->m_iID) == 0x3c) ? 1 : -1];
#endif

#endif
