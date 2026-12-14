#include "engine/geomsbase/zshape.h"
#include "engine/system/abs.h"
#include "openblood/crt.h"

// 0x00174ce4: BasicShape::BasicShape (52 bytes)
BasicShape::BasicShape() {
    m_fLen = -1.0f;
    m_fMinSegLen = 1e38f;
    m_pSegments = 0;
    m_lNrSegments = 0;
}

// 0x00174d18: BasicShape::~BasicShape (16 bytes)
BasicShape::~BasicShape() {}

// 0x00174d28: BasicShape::DefineBezierSpline (224 bytes)
void BasicShape::DefineBezierSpline(ParametricCurve *pSegments, float (*pVerts)[3], int lNrSegments, float fCalcLenStepSize) {
    m_lNrSegments = lNrSegments;
    m_pSegments = pSegments;
    if (!lNrSegments || !pSegments || !pVerts)
        return;
    m_fLen = 0.0f;
    m_fMinSegLen = 1e38f;
    int segment = 0;
    do {
        m_pSegments[segment].DefineBezier(pVerts[0], pVerts[1], pVerts[2], pVerts[3], fCalcLenStepSize);
        m_fLen += m_pSegments[segment].GetLen();
        if (m_pSegments[segment].GetLen() < m_fMinSegLen)
            m_fMinSegLen = m_pSegments[segment].GetLen();
        pVerts += 3;
        ++segment;
    } while (segment != m_lNrSegments);
}

// 0x00174e08: BasicShape::GetLen (64 bytes)
float BasicShape::GetLen() const {
    if (m_fLen < 0.0f)
        m_fLen = CalcShapeLen();
    return m_fLen;
}

// 0x00174e48: BasicShape::GetSplinePos (84 bytes)
void BasicShape::GetSplinePos(float (&p)[3], float t) const {
    float scaled = t * m_lNrSegments;
    int segment = static_cast<int>(scaled);
    if (!(segment < m_lNrSegments))
        segment = m_lNrSegments - 1;
    m_pSegments[segment].GetSplinePos(p, scaled - segment);
}

// 0x00174e9c: BasicShape::GetSplineVelocity (84 bytes)
void BasicShape::GetSplineVelocity(float (&v)[3], float t) const {
    float scaled = t * m_lNrSegments;
    int segment = static_cast<int>(scaled);
    if (!(segment < m_lNrSegments))
        segment = m_lNrSegments - 1;
    m_pSegments[segment].GetSplineVelocity(v, scaled - segment);
}

// 0x00174ef0: BasicShape::GetSplinePosVelocity (148 bytes)
void BasicShape::GetSplinePosVelocity(float (&p)[3], float (&v)[3], float t) const {
    float scaled = t * m_lNrSegments;
    int segment = static_cast<int>(scaled);
    if (!(segment < m_lNrSegments))
        segment = m_lNrSegments - 1;
    float local = scaled - segment;
    m_pSegments[segment].GetSplinePos(p, local);
    m_pSegments[segment].GetSplineVelocity(v, local);
}

// 0x00174f84: BasicShape::CalcShapeLen (72 bytes)
float BasicShape::CalcShapeLen() const {
    m_fLen = 0.0f;
    for (int i = 0; i != m_lNrSegments; i++)
        m_fLen += m_pSegments[i].GetLen();
    return m_fLen;
}

// 0x00174fcc: BasicShape::IsNormalized (160 bytes)
bool BasicShape::IsNormalized() const {
    bool bSplineNormalized = true;
    const float fAvgSegmentLen = GetLen() / static_cast<float>(m_lNrSegments);
    const float fMaxDeviation = fAvgSegmentLen * 0.25f;
    for (int i = 0; i != m_lNrSegments; i++)
        if (ZAbs(fAvgSegmentLen - m_pSegments[i].GetLen()) > fMaxDeviation)
            bSplineNormalized = false;
    return bSplineNormalized;
}

// 0x0017506c: BasicShape::Save (44 bytes)
bool BasicShape::Save(ZSaveGame *pSaveGame) {
    if (m_pSegments)
        delete m_pSegments;
    return true;
}

// 0x00175098: BasicShape::Load (8 bytes)
bool BasicShape::Load(ZLoadGame *pLoadGame) {
    return true;
}

