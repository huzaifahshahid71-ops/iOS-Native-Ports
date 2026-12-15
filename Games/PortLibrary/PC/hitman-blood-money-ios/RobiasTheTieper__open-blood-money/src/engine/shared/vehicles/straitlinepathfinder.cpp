#include "engine/shared/vehicles/straitlinepathfinder.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"

// 0x002669bc: StraitLinePathFinder::StraitLinePathFinder (100 bytes)
StraitLinePathFinder::StraitLinePathFinder() {
    float *vPathDir = m_vPathDir;
    float *vDir = m_vDir;
    m_vPathDir[0] = 1.0f;
    vPathDir[1] = 0.0f;
    vPathDir[2] = 0.0f;
    float fY = vPathDir[1];
    float fX = m_vPathDir[0];
    m_vDir[0] = fX;
    vDir[1] = fY;
    vDir[2] = fY;
}

// 0x00266a68: StraitLinePathFinder::PosToPct (16 bytes)
const float StraitLinePathFinder::PosToPct(const V3 &) const {
    return -1.0f;
}

// 0x00266a78: StraitLinePathFinder::PctToPos (112 bytes)
const V3 &StraitLinePathFinder::PctToPos(float fPct) const {
    ClampPct(fPct);
    m_fPctPos = fPct;
    vaddscalar(m_vPos, StartPos(), m_vPathDir, fPct * PathLength());
    return m_vPos;
}

// 0x00266ae8: StraitLinePathFinder::NextPos (60 bytes)
void StraitLinePathFinder::NextPos(float fDist) {
    PctToPos(m_fPctPos + fDist / PathLength());
}

// 0x00266b24: StraitLinePathFinder::GetPathPctPos (80 bytes)
const float StraitLinePathFinder::GetPathPctPos(float fDist) const {
    float fPct = m_fPctPos + fDist / PathLength();
    ClampPct(fPct);
    return fPct;
}

// 0x00266b74: StraitLinePathFinder::GetPathPos (176 bytes)
void StraitLinePathFinder::GetPathPos(V3 &pos, float fDist) const {
    if (DistToDest() < fDist) {
        fDist = DistToDest();
    }
    V3 vDelta;
    CopyV3(vDelta, m_vPathDir);
    vsetlen(vDelta, fDist);
    const V3 &vCurPos = Pos();
    vadd(pos, vCurPos, vDelta);
}

// 0x00266c24: StraitLinePathFinder::InitNewPath (228 bytes)
void StraitLinePathFinder::InitNewPath() {
    float *vPathDir = m_vPathDir;
    m_vPathDir[0] = DestPos()[0] - StartPos()[0];
    vPathDir[1] = DestPos()[1] - StartPos()[1];
    vPathDir[2] = DestPos()[2] - StartPos()[2];
    float fLength = vnorm(m_vPathDir);
    PathLength(fLength);
    if (fLength < 0.0001220703125f) {
        m_vPathDir[0] = 1.0f;
        vPathDir[1] = 0.0f;
        vPathDir[2] = 0.0f;
        PathLength(0.1f);
    }
    CopyV3(m_vDir, m_vPathDir);
    float fStartPct = 0.0f;
    StartPctPos(fStartPct);
    m_fPctPos = fStartPct;
    DestPctPos(1.0f);
}

// 0x00453034: StraitLinePathFinder::TotalPathLength (8 bytes)
const float StraitLinePathFinder::TotalPathLength() const {
    return PathLength();
}

// 0x0045303c: StraitLinePathFinder::SetSpline (8 bytes)
void StraitLinePathFinder::SetSpline(ZSHAPE *pSpline) {}

// 0x00453044: StraitLinePathFinder::Turning (8 bytes)
const bool StraitLinePathFinder::Turning() const {
    return false;
}

// 0x0045304c: StraitLinePathFinder::GetPathDir (32 bytes)
void StraitLinePathFinder::GetPathDir(V3 &dir, float) const {
    CopyV3(dir, m_vPathDir);
}

// 0x0045306c: StraitLinePathFinder::CalcPathLength (8 bytes)
void StraitLinePathFinder::CalcPathLength() {}

// 0x00266a20: StraitLinePathFinder::LoadSave (72 bytes)
void StraitLinePathFinder::LoadSave(ISerializerStream &stream, const bool bSaving) {
    PathFinderIF::LoadSave(stream, bSaving);
    stream.Exchange("m_vPathDir", m_vPathDir);
}
