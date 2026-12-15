#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FORMATIONCONTROLLER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FORMATIONCONTROLLER_H

class ISerializerStream;

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/zstdlib/zstackarray.h"

struct sPositions {
    float x;
    float y;
    float z;
};

struct sFollower : ZStructureBase {
    sFollower() : lastUpdateTime(0) {}

    REF rActor;
    V3 vRelPos;
    V3 vNextPos;
    bool bPosFixed;
    TIMETYPE lastUpdateTime;
    bool bIsOnFormation;
    static ZPropertyInfo Info;
};

enum eFormation {
    eArrow = 0,
    eColumn = 1,
    eInveseArrow = 2
};

// Script messages the controller handles. The ids are the original literals;
// the script message headers were not recovered, so the names describe the
// effect each message has in Command and FrameUpdate.
enum eFormationMessage {
    MSG_FormationStop = 0x869,
    MSG_FollowerJoinFormation = 0x8a4,
    MSG_StandFormation = 0x8a5,
    MSG_StartToMove = 0x8a6,
    MSG_UpdateFollowerPositions = 0x8b1,
    MSG_UpdatePosition = 0x8b3
};

// Script message "updateposition" payload. The script message header was not
// recovered; the controller sends the follower's next position to its target.
struct zmsg_updateposition {
    float x;
    float y;
    float z;
};

#include "engine/geomsbase/cbaseevent.h"
class ZGEOM;

class CFormationController : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend struct CFormationControllerLayoutCheck;

public:
    void GetFollowers(REFTAB32 &followers);
    void SetFollowers(const REFTAB32 &followers);
    void UpdateFollowersPosition(bool bForceUpdate);
    CFormationController();
    virtual ~CFormationController();
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void PostSave(ISerializerStream &stream);
    void PostInit();
    bool PostLoad(ISerializerStream &stream);
    void Init();
    void Init2();
    void InitPositions();
    void UpdateFormation(sFollower *pFollower);
    void CalcNewPosStraightLine(sFollower *pFollower);
    void CalcNewPosOffsetLine(sFollower *pFollower);
    void InitFormation();
    sFollower *GetClosestFollowerToPoint(float x, float y, float z, bool bIgnoreFixedPosition);
    bool IsFormationReady();

private:
    eFormation m_Formation;             // 0x30
    float m_fDeltaX;                    // 0x34
    float m_fDeltaZ;                    // 0x38
    bool m_bWaitForReadyFormation;      // 0x3c
    bool m_bFormationInitialized;       // 0x3d
    bool m_bStartToMoveSent;            // 0x3e
    ZStackArray<10, sFollower> m_Followers;
    sPositions *m_pPositions;           // 0x1d4
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_cformationcontroller_size[(sizeof(CFormationController) == 0x1d8) ? 1 : -1];
typedef char check_cformationcontroller_align[(__alignof__(CFormationController) == 4) ? 1 : -1];
#endif

#if defined(OPENBLOOD_TARGET_PS2)
struct CFormationControllerLayoutCheck {
    typedef char check_formation_offset[((unsigned int)&(((CFormationController *)0)->m_Formation) == 0x30) ? 1 : -1];
    typedef char check_deltax_offset[((unsigned int)&(((CFormationController *)0)->m_fDeltaX) == 0x34) ? 1 : -1];
    typedef char check_deltaz_offset[((unsigned int)&(((CFormationController *)0)->m_fDeltaZ) == 0x38) ? 1 : -1];
    typedef char check_waitforreadyformation_offset[((unsigned int)&(((CFormationController *)0)->m_bWaitForReadyFormation) == 0x3c)
            ? 1
            : -1];
    typedef char check_formationinitialized_offset[((unsigned int)&(((CFormationController *)0)->m_bFormationInitialized) == 0x3d)
            ? 1
            : -1];
    typedef char check_starttomovesent_offset[((unsigned int)&(((CFormationController *)0)->m_bStartToMoveSent) == 0x3e)
            ? 1
            : -1];
    typedef char check_positions_offset[((unsigned int)&(((CFormationController *)0)->m_pPositions) == 0x1d4) ? 1 : -1];
};
#endif

#endif
