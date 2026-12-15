#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_PATHFOLLOWER_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_PATHFOLLOWER_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/zstdlib/reftab.h"

class ISerializerStream;
class ZGEOM;
class ZLIST;

struct SUsePointEntry {
    float fProbability;
    REF rUsePoint;
};

enum ePathType {
    LOOPING = 0,
    PINGPONG = 1,
    RANDOM = 2,
    ONEWAY = 3
};

struct ZPathFollowerLayoutCheck;

class ZPathFollower : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend struct ZPathFollowerLayoutCheck;

public:
    ZPathFollower();
    virtual ~ZPathFollower();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual void CopyData(ZEventBase *pSource);
    static ZPropertyInfo Info;
    void SetWaypointList(int indx);
    void SetExternalWaypointList(REF rList);
    void SetPathType(ePathType eType) { m_eType = eType; }
    int GetPathType() { return m_eType; }
    REF GetClosestWaypoint();
    REF GetNextWaypoint();
    REF GetCurrentWaypointList();
    REF GetRndUsePoint();
    bool GetUseWalk() { return m_bUseWalk; }
    bool GetPlayAnimsWhileWalking() { return m_bPlayAnimsWhileWalking; }
    void SetWaypointIndex(int index);
    void UseClosestOnStart(bool bUseClosest) { m_bUseClosestOnStart = bUseClosest; }
    bool IsPathFollowerValid() { return m_bPathFollowerIsValid; }
    int NumWayPointLists() { return m_WayPointLists.Count(); }

    enum EPathFollowerMessage {
        MSG_EndOfPath = 0x844
    };

protected:
    REFTAB m_WayPointLists;   // 0x30
    ZLIST *m_pCurrentList;   // 0x4c
    int m_iNrOfLists;   // 0x50
    int m_iNrOfPoints;   // 0x54
    ePathType m_eType;   // 0x58
    bool m_bUseWalk;   // 0x5c
    bool m_bUseClosestOnStart;  // 0x5d
    bool m_bPlayAnimsWhileWalking;  // 0x5e
    unsigned char unknown_05f[1];
    int m_iDirection;   // 0x60
    int m_iCurrentWayPointIndx;  // 0x64
    bool m_bPathFollowerIsValid;  // 0x68
    unsigned char unknown_069[3];

private:
    static SUsePointEntry m_UsePointSelectList[64];
};

typedef char check_zpathfollower_size[(sizeof(void *) != 4 || (sizeof(ZPathFollower) == 0x6c)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZPathFollowerLayoutCheck {
    typedef char check_zpathfollower_waypointlists_offset[((unsigned int)&(((ZPathFollower *)0)->m_WayPointLists) == 0x30) ? 1 : -1];
    typedef char check_zpathfollower_currentlist_offset[((unsigned int)&(((ZPathFollower *)0)->m_pCurrentList) == 0x4c) ? 1 : -1];
    typedef char check_zpathfollower_type_offset[((unsigned int)&(((ZPathFollower *)0)->m_eType) == 0x58) ? 1 : -1];
    typedef char check_zpathfollower_direction_offset[((unsigned int)&(((ZPathFollower *)0)->m_iDirection) == 0x60) ? 1 : -1];
    typedef char check_zpathfollower_valid_offset[((unsigned int)&(((ZPathFollower *)0)->m_bPathFollowerIsValid) == 0x68) ? 1 : -1];
};
#endif

#endif
