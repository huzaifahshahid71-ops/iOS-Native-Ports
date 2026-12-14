#include "engine/shared/vehicles/editorsplinepathfinder.h"
#include "engine/geomsextend/editorspline.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"

// 0x00266d08: ZEditorSplinePathFinder::ZEditorSplinePathFinder (84 bytes)
ZEditorSplinePathFinder::ZEditorSplinePathFinder() {
    m_pSpline = 0;
    m_fTotalLength = -1.0f;
}

// 0x00266d5c: ZEditorSplinePathFinder::LoadSave (136 bytes)
void ZEditorSplinePathFinder::LoadSave(ISerializerStream &stream, const bool bSaving) {
    m_MoveStruct.LoadSave(stream);
    stream.Exchange("m_fTotalLength", m_fTotalLength);
    stream.Exchange("m_vSplineBegin", m_vSplineBegin);
    stream.Exchange("m_vSplineEnd", m_vSplineEnd);
    PathFinderIF::LoadSave(stream, bSaving);
}

// 0x00266de4: ZEditorSplinePathFinder::PosToPct (16 bytes)
const float ZEditorSplinePathFinder::PosToPct(const V3 &) const {
    return -1.0f;
}

// 0x00266df4: ZEditorSplinePathFinder::PctToPos (12 bytes)
const V3 &ZEditorSplinePathFinder::PctToPos(float) const {
    return m_vPos;
}

// 0x00266e00: ZEditorSplinePathFinder::NextPos (364 bytes)
void ZEditorSplinePathFinder::NextPos(float fDeltaDist) {
    if (fDeltaDist <= 0)
        return;
    m_pSpline->MoveForward(&m_MoveStruct, fDeltaDist);
    m_pSpline->GetPos(&m_MoveStruct, m_vPos);
    m_pSpline->GetRootPoint(m_vPos);
    m_pSpline->GetSpeed(&m_MoveStruct, m_vDir);
    m_pSpline->GetRootVect(m_vDir);
    vnorm(m_vDir);
    vscalar(m_vDir, DirFactor());
    m_fPctPos = static_cast<float>(m_MoveStruct.iCurve) / (m_pSpline->GetNumPoints() - 1);
    m_fPctPos += m_MoveStruct.fDone / (m_pSpline->GetNumPoints() - 1);
}

// 0x00266f6c: ZEditorSplinePathFinder::Turning (104 bytes)
const bool ZEditorSplinePathFinder::Turning() const {
    V3 direction;
    GetPathDir(direction, 50.0f);
    return vangle(direction, m_vDir) > 0.01745329052209854f;
}

// 0x00266fd4: ZEditorSplinePathFinder::GetPathPctPos (8 bytes)
const float ZEditorSplinePathFinder::GetPathPctPos(float) const {
    return 0.0f;
}

// 0x00266fdc: ZEditorSplinePathFinder::GetPathPos (276 bytes)
void ZEditorSplinePathFinder::GetPathPos(V3 &vPos, float fDeltaDist) const {
    if (!m_pSpline)
        return;
    SSplineMover moveStruct;
    moveStruct = m_MoveStruct;
    m_pSpline->MoveForward(&moveStruct, fDeltaDist);
    m_pSpline->GetPos(&moveStruct, vPos);
    m_pSpline->GetRootPoint(vPos);
}

// 0x002670f0: ZEditorSplinePathFinder::GetPathDir (284 bytes)
void ZEditorSplinePathFinder::GetPathDir(V3 &vDir, float fDeltaDist) const {
    if (!m_pSpline)
        return;
    SSplineMover moveStruct;
    moveStruct = m_MoveStruct;
    m_pSpline->MoveForward(&moveStruct, fDeltaDist);
    m_pSpline->GetSpeed(&moveStruct, vDir);
    m_pSpline->GetRootVect(vDir);
    vnorm(vDir);
}

// 0x0026720c: ZEditorSplinePathFinder::SetSpline (336 bytes)
void ZEditorSplinePathFinder::SetSpline(ZEditorSpline *pSpline) {
    m_pSpline = pSpline;
    if (m_pSpline) {
        m_pSpline->ResetMover(&m_MoveStruct);
        m_pSpline->GetPos(&m_MoveStruct, m_vPos);
        m_pSpline->GetRootPoint(m_vPos);
        m_pSpline->GetSpeed(&m_MoveStruct, m_vDir);
        vnorm(m_vDir);
        CopyV3(m_vSplineBeginDir, m_vDir);
        m_pSpline->GetPos(&m_MoveStruct, m_vSplineBegin);
        m_pSpline->GetRootPoint(m_vSplineBegin);
        CopyV3(m_vSplineEnd, m_pSpline->GetPointPtr(m_pSpline->GetNumPoints() - 1)->vPosition);
        m_pSpline->GetRootPoint(m_vSplineEnd);
        m_fTotalLength = TotalPathLength();
    }
}

// 0x0026735c: ZEditorSplinePathFinder::InitNewPath (36 bytes)
void ZEditorSplinePathFinder::InitNewPath() {
    if (m_pSpline) {
        StartPctPos(0.0f);
        DestPctPos(1.0f);
    }
}

// 0x00267380: ZEditorSplinePathFinder::CalcPathLength (88 bytes)
void ZEditorSplinePathFinder::CalcPathLength() {
    if (m_pSpline) {
        float fNewPathLenght = ZAbs(DestPctPos() - StartPctPos()) * TotalPathLength();
        PathLength(fNewPathLenght);
    }
}

// 0x002673d8: ZEditorSplinePathFinder::TotalPathLength (248 bytes)
const float ZEditorSplinePathFinder::TotalPathLength() const {
    if (m_fTotalLength > 0)
        return m_fTotalLength;
    if (!m_pSpline || m_pSpline->GetNumPoints() < 2)
        return 0;
    V3 previous;
    CopyV3(previous, m_pSpline->GetPointPtr(0)->vPosition);
    float length = 0;
    for (uint32 point = 1; point < m_pSpline->GetNumPoints(); ++point) {
        V3 position;
        CopyV3(position, m_pSpline->GetPointPtr(point)->vPosition);
        length += vdist(position, previous);
        CopyV3(previous, position);
    }
    m_fTotalLength = length;
    return length;
}

// 0x00453074: ZEditorSplinePathFinder::SplineBegin (12 bytes)
const V3 &ZEditorSplinePathFinder::SplineBegin() const {
    return m_vSplineBegin;
}

// 0x00453080: ZEditorSplinePathFinder::SplineEnd (12 bytes)
const V3 &ZEditorSplinePathFinder::SplineEnd() const {
    return m_vSplineEnd;
}

// 0x0045308c: ZEditorSplinePathFinder::SplineBeginDir (12 bytes)
const V3 &ZEditorSplinePathFinder::SplineBeginDir() const {
    return m_vSplineBeginDir;
}

// 0x00453098: ZEditorSplinePathFinder::ConvertPathCoordsToGlobalCoords (24 bytes)
void ZEditorSplinePathFinder::ConvertPathCoordsToGlobalCoords(V3 &pos) {
    m_pSpline->GetRootPoint(pos);
}

