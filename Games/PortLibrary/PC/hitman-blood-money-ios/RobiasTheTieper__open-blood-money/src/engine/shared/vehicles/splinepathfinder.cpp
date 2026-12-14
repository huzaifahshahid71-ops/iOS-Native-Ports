#include "engine/shared/vehicles/splinepathfinder.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zshape.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"

// 0x0026639c: SplinePathFinder::SplinePathFinder (108 bytes)
SplinePathFinder::SplinePathFinder() {
    m_fTotalLength = 0.0f;
    m_pSpline = 0;
    m_fFindClosestStepSize = 0.1f;
    float *vSplineBegin = m_vSplineBegin;
    float *vSplineEnd = m_vSplineEnd;
    float fZero = m_fTotalLength;
    vSplineBegin[1] = vSplineBegin[2] = fZero;
    m_vSplineBegin[0] = fZero;
    vSplineEnd[1] = vSplineEnd[2] = fZero;
    m_vSplineEnd[0] = fZero;
}

// 0x002664a0: SplinePathFinder::PosToPct (16 bytes)
const float SplinePathFinder::PosToPct(const V3 &) const {
    return -1.0f;
}

// 0x002664b0: SplinePathFinder::PctToPos (160 bytes)
const V3 &SplinePathFinder::PctToPos(float fPct) const {
    if (!m_pSpline) {
        return m_vPos;
    }
    ClampPct(fPct);
    m_fPctPos = fPct;
    m_pSpline->GetSplinePosVelocityRoot(m_vPos, m_vDir, fPct);
    vnorm(m_vDir);
    vscalar(m_vDir, DirFactor());
    return m_vPos;
}

// 0x00266550: SplinePathFinder::NextPos (116 bytes)
void SplinePathFinder::NextPos(float fDist) {
    PctToPos(m_fPctPos + fDist / m_fTotalLength);
    m_pSpline->GetSplineVelocityRoot(m_vDir, m_fPctPos);
    vnorm(m_vDir);
    vscalar(m_vDir, DirFactor());
}

// 0x002665c4: SplinePathFinder::Turning (96 bytes)
const bool SplinePathFinder::Turning() const {
    V3 vDir;
    SplinePathFinder::GetPathDir(vDir, 50.0f);
    return vangle(vDir, m_vDir) > 0.01745329052209854f;
}

// 0x00266624: SplinePathFinder::GetPathPctPos (100 bytes)
const float SplinePathFinder::GetPathPctPos(float fDist) const {
    if (!m_pSpline) {
        return 0.0f;
    }
    float fPct = m_fPctPos + fDist / m_fTotalLength * DirFactor();
    ClampPct(fPct);
    return fPct;
}

// 0x00266688: SplinePathFinder::GetPathPos (112 bytes)
void SplinePathFinder::GetPathPos(V3 &pos, float fDist) const {
    if (m_pSpline) {
        float fPct = m_fPctPos + fDist / m_fTotalLength * DirFactor();
        ClampPct(fPct);
        m_pSpline->GetSplinePosRoot(pos, fPct);
    }
}

// 0x002666f8: SplinePathFinder::GetPathDir (136 bytes)
void SplinePathFinder::GetPathDir(V3 &dir, float fDist) const {
    if (m_pSpline) {
        float fPct = m_fPctPos + fDist / m_fTotalLength * DirFactor();
        ClampPct(fPct);
        m_pSpline->GetSplineVelocityRoot(dir, fPct);
        vnorm(dir);
    }
}

// 0x00266780: SplinePathFinder::SetSpline (328 bytes)
void SplinePathFinder::SetSpline(ZSHAPE *pSpline) {
    m_pSpline = pSpline;
    if (m_pSpline) {
        StartPctPos(0.0f);
        DestPctPos(1.0f);
        StartPos(PctToPos(0.0f));
        DestPos(PctToPos(DestPctPos()));
        m_fPctPos = StartPctPos();
        m_pSpline->GetSplineVelocityRoot(m_vDir, m_fPctPos);
        vnorm(m_vDir);
        DirFactor(1.0f);
        m_fTotalLength = m_pSpline->m_S.GetLen();
        m_fFindClosestStepSize = 25.0f / m_fTotalLength;
        CopyV3(m_vSplineBegin, StartPos());
        CopyV3(m_vSplineEnd, DestPos());
    }
}

// 0x002668c8: SplinePathFinder::InitNewPath (196 bytes)
void SplinePathFinder::InitNewPath() {
    if (m_pSpline) {
        StartPctPos(m_pSpline->GetClosestPoint(StartPos(), m_fFindClosestStepSize));
        DestPctPos(m_pSpline->GetClosestPoint(DestPos(), m_fFindClosestStepSize));
        float fDiff = DestPctPos() - StartPctPos();
        if (fDiff < 0.0f)
            DirFactor(-1.0f);
        else
            DirFactor(1.0f);
        m_fPctPos = StartPctPos();
        m_pSpline->GetSplineVelocityRoot(m_vDir, m_fPctPos);
        vnorm(m_vDir);
        vscalar(m_vDir, DirFactor());
    }
}

// 0x0026698c: SplinePathFinder::CalcPathLength (48 bytes)
void SplinePathFinder::CalcPathLength() {
    if (m_pSpline) {
        float fNewPathLenght = ZAbs(DestPctPos() - StartPctPos()) * m_fTotalLength;
        PathLength(fNewPathLenght);
    }
}

// 0x0045300c: SplinePathFinder::IsSpline (8 bytes)
const bool SplinePathFinder::IsSpline() const {
    return true;
}

// 0x00453014: SplinePathFinder::SplineBegin (12 bytes)
const V3 &SplinePathFinder::SplineBegin() const {
    return m_vSplineBegin;
}

// 0x00453020: SplinePathFinder::SplineEnd (12 bytes)
const V3 &SplinePathFinder::SplineEnd() const {
    return m_vSplineEnd;
}

// 0x0045302c: SplinePathFinder::TotalPathLength (8 bytes)
const float SplinePathFinder::TotalPathLength() const {
    return m_fTotalLength;
}

// 0x00266408: SplinePathFinder::LoadSave (152 bytes)
void SplinePathFinder::LoadSave(ISerializerStream &stream, const bool bSaving) {
    stream.Exchange("m_fTotalLength", m_fTotalLength);
    stream.Exchange("m_fFindClosestStepSize", m_fFindClosestStepSize);
    stream.Exchange("m_vSplineBegin", m_vSplineBegin);
    stream.Exchange("m_vSplineEnd", m_vSplineEnd);
    PathFinderIF::LoadSave(stream, bSaving);
}
