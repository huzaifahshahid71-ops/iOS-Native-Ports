#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_SPLINEPATHFINDER_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_SPLINEPATHFINDER_H

#include "openblood/engine_types.h"
#include "engine/shared/vehicles/pathfinderif.h"

class SplinePathFinder : public PathFinderIF {
public:
    SplinePathFinder();

    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const bool IsSpline() const;
    virtual const V3 &SplineBegin() const;
    virtual const V3 &SplineEnd() const;
    virtual const float TotalPathLength() const;
    virtual const float PosToPct(const V3 &pos) const;
    virtual const V3 &PctToPos(float fPct) const;
    virtual void NextPos(float fDist);
    virtual const bool Turning() const;
    virtual const float GetPathPctPos(float fDist) const;
    virtual void GetPathPos(V3 &pos, float fDist) const;
    virtual void GetPathDir(V3 &dir, float fDist) const;
    virtual void SetSpline(ZSHAPE *pSpline);

protected:
    virtual void InitNewPath();
    virtual void CalcPathLength();

private:
    ZSHAPE *m_pSpline;                           // 0x48
    float m_fTotalLength;                        // 0x4c
    float m_fFindClosestStepSize;                // 0x50
    V3 m_vSplineBegin;                           // 0x54
    V3 m_vSplineEnd;                             // 0x60
};

typedef char check_splinepathfinder_size[(sizeof(void *) != 4 || (sizeof(SplinePathFinder) == 0x6c)) ? 1 : -1];

#endif
