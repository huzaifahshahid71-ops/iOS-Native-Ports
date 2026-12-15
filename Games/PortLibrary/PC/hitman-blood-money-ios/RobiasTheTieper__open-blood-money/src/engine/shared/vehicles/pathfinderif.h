#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_PATHFINDERIF_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_PATHFINDERIF_H

#include "openblood/engine_types.h"
#include "engine/shared/v3copy.h"
#include "engine/system/minmaxoperator.h"

class ISerializerStream;
class ZSHAPE;
class ZEditorSpline;

inline void ClampPct(float &fPct) {
    fPct = (0.0f <= fPct) ? ZMIN(fPct, 1.0f) : 0.0f;
}

class PathFinderIF {
public:
    PathFinderIF();

    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const bool IsSpline() const;
    virtual const V3 &SplineBegin() const;
    virtual const V3 &SplineEnd() const;
    virtual void ConvertPathCoordsToGlobalCoords(V3 &pos);
    virtual const float TotalPathLength() const = 0;
    virtual const float PosToPct(const V3 &pos) const = 0;
    virtual const V3 &PctToPos(float fPct) const = 0;
    virtual void NextPos(float fDist) = 0;
    virtual const bool Turning() const = 0;
    virtual const float GetPathPctPos(float fDist) const = 0;
    virtual void GetPathPos(V3 &pos, float fDist) const = 0;
    virtual void GetPathDir(V3 &dir, float fDist) const = 0;
    virtual void SetSpline(ZSHAPE *pSpline);
    virtual void SetSpline(ZEditorSpline *pSpline);

    void StartNewPath(const V3 &vStartPos, const V3 &vDestPos);
    void InitPos(const V3 &pos) { CopyV3(m_vPos, pos); }
    const float PathLength() const { return m_fPathLength; }
    const V3 &StartPos() const { return m_vStartPos; }
    const V3 &DestPos() const { return m_vDestPos; }
    const float StartPctPos() const { return m_fStartPctPos; }
    const float DestPctPos() const { return m_fDestPctPos; }
    const V3 &Pos() const { return m_vPos; }
    const V3 &Dir() const { return m_vDir; }
    const float PctPos() const { return m_fPctPos; }
    const float DistToDest() const;
    const float DirFactor() const { return m_fDirFactor; }
    void DirFactor(float fDirFactor) { m_fDirFactor = fDirFactor; }

protected:
    virtual void InitNewPath() = 0;
    virtual void CalcPathLength() = 0;
    void PathLength(float fPathLength) { m_fPathLength = fPathLength; }
    void StartPctPos(float fStartPctPos) { m_fStartPctPos = fStartPctPos; }
    void DestPctPos(float fDestPctPos) { m_fDestPctPos = fDestPctPos; }
    void StartPos(const V3 &vStart) { CopyV3(m_vStartPos, vStart); }
    void DestPos(const V3 &vDest) { CopyV3(m_vDestPos, vDest); }

    mutable V3 m_vPos;                           // 0x04
    mutable V3 m_vDir;                           // 0x10
    mutable float m_fPctPos;                     // 0x1c

private:
    V3 m_vStartPos;                              // 0x20
    V3 m_vDestPos;                               // 0x2c
    float m_fStartPctPos;                        // 0x38
    float m_fDestPctPos;                         // 0x3c
    float m_fPathLength;                         // 0x40
    float m_fDirFactor;                          // 0x44
};

typedef char check_pathfinderif_size[(sizeof(void *) != 4 || (sizeof(PathFinderIF) == 0x48)) ? 1 : -1];

#endif
