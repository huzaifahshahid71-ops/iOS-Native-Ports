#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_EDITORSPLINEPATHFINDER_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_EDITORSPLINEPATHFINDER_H

#include "openblood/engine_types.h"
#include "engine/shared/vehicles/pathfinderif.h"
#include "engine/geomsextend/editorspline.h"

class ZEditorSplinePathFinder : public PathFinderIF {
public:
    ZEditorSplinePathFinder();

    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const V3 &SplineBegin() const;
    virtual const V3 &SplineEnd() const;
    virtual void ConvertPathCoordsToGlobalCoords(V3 &pos);
    virtual const float TotalPathLength() const;
    virtual const float PosToPct(const V3 &pos) const;
    virtual const V3 &PctToPos(float fPct) const;
    virtual void NextPos(float fDeltaDist);
    virtual const bool Turning() const;
    virtual const float GetPathPctPos(float fDist) const;
    virtual void GetPathPos(V3 &vPos, float fDeltaDist) const;
    virtual void GetPathDir(V3 &vDir, float fDeltaDist) const;
    virtual void SetSpline(ZEditorSpline *pSpline);
    virtual const V3 &SplineBeginDir() const;

protected:
    virtual void InitNewPath();
    virtual void CalcPathLength();

private:
    ZEditorSpline *m_pSpline;                    // 0x48
    SSplineMover m_MoveStruct;
    mutable float m_fTotalLength;                        // 0x94
    V3 m_vSplineBegin;                           // 0x98
    V3 m_vSplineEnd;                             // 0xa4
    V3 m_vSplineBeginDir;                        // 0xb0
};

typedef char check_editorsplinepathfinder_size[(sizeof(void *) != 4 || (sizeof(ZEditorSplinePathFinder) == 0xbc)) ? 1 : -1];

#endif
