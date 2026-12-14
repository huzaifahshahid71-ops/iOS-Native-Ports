#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_BASEMOVER_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_BASEMOVER_H

#include "openblood/engine_types.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/shared/vehicles/basemoveraudio.h"
#include "engine/zstdlib/ztreftab.h"

struct ZVehicle;
class PathFinderIF;
class ISerializerStream;

class ZSHAPE;
class BaseMover {
public:
    BaseMover();
    virtual ~BaseMover();
    virtual void Init();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual void InitPos(const V3 &vCurPos) = 0;
    virtual void SetSpline(ZSHAPE *pSpline);
    virtual void FrameUpdate() = 0;
    virtual void MoveTo(const V3 &vPos, bool bStopAtDest) = 0;
    virtual void SetMoveParams(float fDefaultSpd, float fDefaultTurnSpd, float fDefaultAcc, float fDefaultDecc) = 0;
    virtual void Stop(float fStopDist) = 0;
    virtual float SteerAngle() const;
    virtual const V3 &Pos() const = 0;
    virtual const V3 &Dir() const = 0;
    virtual const float Spd() const = 0;
    virtual const float Acc() const = 0;
    virtual const float DirFactor() const = 0;
    virtual bool IsHumanMover() const;
    virtual PathFinderIF *PathFinder() const;
    virtual void PathFinder(PathFinderIF *pPathFinder);

    ZVehicle *Vehicle() const { return m_pVehicle; }
    void Vehicle(ZVehicle *pVehicle) {
        m_pVehicle = pVehicle;
        m_Audio.SetVehicle(*pVehicle);
    }

protected:
    void UpdateWarningSystem();

private:
    friend struct BaseMoverLayoutCheck;
    void InitWarningSystem();
    float WarnLookAheadDist() const { return m_fWarnLookAheadTime * Spd(); }
    float ObstacleSpacing() const {
        return (m_vWarningBoxSize[2] + m_vWarningBoxSize[2]) * WARN_BOX_LEN_FAC;
    }
    const unsigned int ActiveObstacleCount() const;
    static const unsigned int MAX_OBSTACLE_COUNT = 2;
    static const float WARN_BOX_LEN_FAC;
    ZVehicle *m_pVehicle;                  // 0x04
    float m_fWarnLookAheadTime;            // 0x08
    ZStackArray<2, PF4::ZDynamicObstacle> m_DynObstacles; // 0x0c
    V3 m_vWarningBoxSize;                  // 0x308
protected:
    ZBaseMoverAudio m_Audio;               // 0x314
};

typedef char check_basemover_size[(sizeof(void *) != 4 || (sizeof(BaseMover) == 0x324)) ? 1 : -1];
typedef char check_basemover_align[(sizeof(void *) != 4 || (__alignof__(BaseMover) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct BaseMoverLayoutCheck {
    typedef char check_basemover_vehicle_offset[((unsigned int)&(((BaseMover *)0)->m_pVehicle) == 0x4) ? 1 : -1];
    typedef char check_basemover_warnlookaheadtime_offset[((unsigned int)&(((BaseMover *)0)->m_fWarnLookAheadTime) == 0x8) ? 1 : -1];
    typedef char check_basemover_dynobstacles_offset[((unsigned int)&(((BaseMover *)0)->m_DynObstacles) == 0xc) ? 1 : -1];
    typedef char check_basemover_warningboxsize_offset[((unsigned int)&(((BaseMover *)0)->m_vWarningBoxSize) == 0x308) ? 1 : -1];
    typedef char check_basemover_audio_offset[((unsigned int)&(((BaseMover *)0)->m_Audio) == 0x314) ? 1 : -1];
};
#endif

#endif
