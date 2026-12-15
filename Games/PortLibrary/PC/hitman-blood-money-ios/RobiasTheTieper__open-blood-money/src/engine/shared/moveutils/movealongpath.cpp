#include "engine/shared/moveutils/movealongpath.h"
#include "engine/geomsbase/zshape.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/minmaxoperator.h"

// 0x00260660: CMoveAlongPath::GetDir (160 bytes)
void CMoveAlongPath::GetDir(V3 &vDir, float fSplineVal) {
    fSplineVal = fSplineVal >= 0.0f ? ZMIN(fSplineVal, 1.0f) : 0.0f;
    if (m_pPath) {
        m_pPath->m_S.GetSplineVelocity(vDir, fSplineVal);
        m_pPath->GetRootVect(vDir);
        vscalar(vDir, m_fDirFactor);
        vnorm(vDir);
    } else {
        vsetzero(vDir);
    }
}

// 0x00260700: CMoveAlongPath::CalcTurnAngle (240 bytes)
float CMoveAlongPath::CalcTurnAngle(float fSplineVal, float fDeltaDist) {
    V3 vDir1;
    V3 vDir2;
    V3 vPosDummy;
    V3 vCross;
    if (!m_pPath)
        return 0.0f;
    m_pPath->m_S.GetSplinePosVelocity(vPosDummy, vDir1, fSplineVal);
    float fSplineVal2 = fSplineVal + fDeltaDist / m_fPathLength * m_fDirFactor;
    fSplineVal2 = fSplineVal2 >= 0.0f ? ZMIN(fSplineVal2, 1.0f) : 0.0f;
    m_pPath->m_S.GetSplinePosVelocity(vPosDummy, vDir2, fSplineVal2);
    float fAngle = vangle(vDir1, vDir2);
    vcross(vCross, vDir1, vDir2);
    if (vCross[1] < 0.0f)
        fAngle = -fAngle;
    return fAngle;
}

// 0x002607f0: CMoveAlongPath::UpdateTurnState (156 bytes)
void CMoveAlongPath::UpdateTurnState() {
    switch (m_eTurnState) {
    case eStrait:
        if (TurnAhead())
            m_eTurnState = eTurnDetected;
        break;
    case eTurnDetected:
        m_eTurnState = eMovingToTurn;
        break;
    case eMovingToTurn:
        if (Turning())
            m_eTurnState = eTurning;
        break;
    case eTurning:
        if (!Turning())
            m_eTurnState = eTurnDone;
        break;
    case eTurnDone:
        m_eTurnState = eStrait;
        break;
    }
}

// 0x0026088c: CMoveAlongPath::TurnAhead (164 bytes)
bool CMoveAlongPath::TurnAhead() {
    V3 vDirCur;
    V3 vDirDistAhead;
    float fTestTurnDist = m_fSpeed * m_fTurnDetectFac * m_fDirFactor;
    float fCurSplVal = m_fSplineVal;
    float fSplVal = fCurSplVal + fTestTurnDist / m_fPathLength;
    GetDir(vDirCur, fCurSplVal);
    GetDir(vDirDistAhead, fSplVal);
    return vangle(vDirCur, vDirDistAhead) > 0.7853980660438538f;
}

// 0x00260930: CMoveAlongPath::Turning (72 bytes)
bool CMoveAlongPath::Turning() {
    float fAbs = ZAbs(CalcTurnAngle(m_fSplineVal, 50.0f));
    return fAbs > DegToRad(1.0f);
}

