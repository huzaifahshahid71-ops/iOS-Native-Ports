#include "engine/shared/vehicles/pathfinderif.h"
#include "engine/serializerlib/serializerstream.h"

// 0x00265668: PathFinderIF::PathFinderIF (116 bytes)
PathFinderIF::PathFinderIF() {
    m_fPctPos = 0.0f;
    m_fStartPctPos = 0.0f;
    m_fDestPctPos = 0.0f;
    m_fPathLength = 0.0f;
    m_fDirFactor = 1.0f;
    float *vPos = m_vPos;
    float *vDir = m_vDir;
    float *vStartPos = m_vStartPos;
    float *vDestPos = m_vDestPos;
    float fZero = m_fPctPos;
    vPos[1] = vPos[2] = fZero;
    m_vPos[0] = fZero;
    vDir[1] = vDir[2] = fZero;
    m_vDir[0] = fZero;
    vStartPos[1] = vStartPos[2] = fZero;
    m_vStartPos[0] = fZero;
    vDestPos[1] = vDestPos[2] = fZero;
    m_vDestPos[0] = fZero;
}

// 0x002656dc: PathFinderIF::LoadSave (224 bytes)
void PathFinderIF::LoadSave(ISerializerStream &stream, const bool bSaving) {
    stream.Exchange("m_vPos", m_vPos);
    stream.Exchange("m_vDir", m_vDir);
    stream.Exchange("m_fPctPos", m_fPctPos);
    stream.Exchange("m_vStartPos", m_vStartPos);
    stream.Exchange("m_vDestPos", m_vDestPos);
    stream.Exchange("m_fStartPctPos", m_fStartPctPos);
    stream.Exchange("m_fDestPctPos", m_fDestPctPos);
    stream.Exchange("m_fPathLength", m_fPathLength);
    stream.Exchange("m_fDirFactor", m_fDirFactor);
}

// 0x002657bc: PathFinderIF::StartNewPath (144 bytes)
void PathFinderIF::StartNewPath(const V3 &vStartPos, const V3 &vDestPos) {
    StartPos(vStartPos);
    DestPos(vDestPos);
    InitPos(vStartPos);
    InitNewPath();
    CalcPathLength();
}

// 0x0026584c: PathFinderIF::DistToDest (80 bytes)
const float PathFinderIF::DistToDest() const {
    float fRemaining = m_fDestPctPos - m_fPctPos;
    return fRemaining * TotalPathLength() * m_fDirFactor;
}

// 0x00452ec8: PathFinderIF::IsSpline (8 bytes)
const bool PathFinderIF::IsSpline() const {
    return false;
}

static const V3 V_ZERO = { 0.0f, 0.0f, 0.0f };

// 0x00452ed0: PathFinderIF::SplineBegin (12 bytes)
const V3 &PathFinderIF::SplineBegin() const {
    return V_ZERO;
}

// 0x00452edc: PathFinderIF::SplineEnd (12 bytes)
const V3 &PathFinderIF::SplineEnd() const {
    return V_ZERO;
}

// 0x00452ee8: PathFinderIF::ConvertPathCoordsToGlobalCoords (8 bytes)
void PathFinderIF::ConvertPathCoordsToGlobalCoords(V3 &) {}

void PathFinderIF::SetSpline(ZSHAPE *) {}

void PathFinderIF::SetSpline(ZEditorSpline *) {}

