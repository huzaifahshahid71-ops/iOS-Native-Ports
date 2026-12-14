#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_STRAITLINEPATHFINDER_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_STRAITLINEPATHFINDER_H

#include "openblood/engine_types.h"
#include "engine/shared/vehicles/pathfinderif.h"

class StraitLinePathFinder : public PathFinderIF {
public:
    StraitLinePathFinder();

    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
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
    V3 m_vPathDir;                               // 0x48
};

typedef char check_straitlinepathfinder_size[(sizeof(void *) != 4 || (sizeof(StraitLinePathFinder) == 0x54)) ? 1 : -1];

#endif
