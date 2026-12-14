#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_MOVEUTILS_MOVEALONGPATH_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_MOVEUTILS_MOVEALONGPATH_H

#include "engine/serializerlib/rtp.h"
#include "engine/shared/vehicles/pathmover.h"

class CMoveAlongPath : private RTP::cBase {
public:
    virtual ~CMoveAlongPath();
    virtual void MoveToSplineVal(float fSplineVal, bool bStopAtDest);
    virtual float OffsetSplineVal(float fDist);
    virtual void SetTargetSpeed(float fSpeed, float fAccel);
    virtual float GetSplineVal() const;
    virtual float PathLength() const;
    virtual float DirFactor() const;
    virtual float DistToDest() const;
    virtual ZSHAPE *GetPath();
    virtual void SetSplineVal(float fSplineVal);
    virtual float CalcAcceleration(float fDist, float fEndSpd);
    void GetDir(V3 &vDir, float fSplineVal);
    float CalcTurnAngle(float fSplineVal, float fDeltaDist);
    void UpdateTurnState();
    bool TurnAhead();
    bool Turning();
private:
    friend struct CMoveAlongPathLayoutCheck;
    float m_fSplineVal;
    V3 m_vPos;
    V3 m_vDir;
    float m_fDirFactor;
    float m_fSpeed;
    float m_fAccel;
    float m_fTargetSpeed;
    float m_fDistToDest;
    bool m_bReachedDest;
    ETurnState m_eTurnState;
    EMoveState m_eMoveState;
    float m_fNextStartSplineVal;
    bool m_bStopAtDest;
    float m_fDestSplineVal;
    bool m_bTempStop;
    float m_fTempStopStartTime;
    ZSHAPE *m_pPath;
    ZSHAPE *m_pNextPath;
    float m_fPathLength;
    float m_fDefaultSpeed;
    float m_fDefaultAccel;
    float m_fStopDeccel;
    float m_fTurnDetectFac;
};

#if defined(OPENBLOOD_TARGET_PS2)
struct CMoveAlongPathLayoutCheck {
    typedef char check_spline_value[((unsigned int)&((CMoveAlongPath *)0)->m_fSplineVal == 0x04) ? 1 : -1];
    typedef char check_direction_factor[((unsigned int)&((CMoveAlongPath *)0)->m_fDirFactor == 0x20) ? 1 : -1];
    typedef char check_turn_state[((unsigned int)&((CMoveAlongPath *)0)->m_eTurnState == 0x38) ? 1 : -1];
    typedef char check_path[((unsigned int)&((CMoveAlongPath *)0)->m_pPath == 0x54) ? 1 : -1];
    typedef char check_path_length[((unsigned int)&((CMoveAlongPath *)0)->m_fPathLength == 0x5c) ? 1 : -1];
    typedef char check_turn_detection[((unsigned int)&((CMoveAlongPath *)0)->m_fTurnDetectFac == 0x6c) ? 1 : -1];
};

typedef char check_cmovealongpath_size[(sizeof(CMoveAlongPath) == 0x70) ? 1 : -1];
#endif

#endif
