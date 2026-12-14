#include "engine/shared/vehicles/pathmover.h"
#include "engine/shared/vehicles/pathfinderif.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/shared/vehicles/zvehicle.h"
#include "engine/shared/vehicles/basemovemodel.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"

// 0x0026589c: PathMover::PathMover (192 bytes)
PathMover::PathMover() {
    m_pPathFinder = 0;
    m_fSpd = 0.0f;
    m_fAcc = 0.0f;
    m_fTargetSpd = 0.0f;
    m_fDistToDest = 0.0f;
    m_bReachedDest = true;
    m_eMoveState = eNoDestRequested;
    m_eTurnState = eStrait;
    m_bStopAtDest = true;
    m_bTempStop = false;
    m_fTempStopStartTime = -1.0f;
    m_fDefaultSpd = 100.0f;
    m_fDefaultTurnSpd = 50.0f;
    m_fDefaultAcc = 50.0f;
    m_fDefaultDecc = 50.0f;
    m_msgPathFinished = g_pEngineData->RegisterZMsg("PATHFINISHED", 0, 0, 0);
}

// 0x0026595c: PathMover::LoadSave (456 bytes)
void PathMover::LoadSave(ISerializerStream &stream, const bool bSaving) {
    m_pPathFinder->LoadSave(stream, bSaving);
    stream.Exchange("m_fSpd", m_fSpd);
    stream.Exchange("m_fAcc", m_fAcc);
    stream.Exchange("m_fTargetSpd", m_fTargetSpd);
    stream.Exchange("m_fDistToDest", m_fDistToDest);
    stream.Exchange("m_bReachedDest", m_bReachedDest);
    if (!bSaving) {
        uint32 iLoadedState;
        stream.Exchange("m_eMoveState", iLoadedState);
        m_eMoveState = static_cast<EMoveState>(iLoadedState);
        stream.Exchange("m_eTurnState", iLoadedState);
        m_eTurnState = static_cast<ETurnState>(iLoadedState);
    } else {
        uint32 iSavedState = m_eMoveState;
        stream.Exchange("m_eMoveState", iSavedState);
        iSavedState = m_eTurnState;
        stream.Exchange("m_eTurnState", iSavedState);
    }
    stream.Exchange("m_bStopAtDest", m_bStopAtDest);
    stream.Exchange("m_bTempStop", m_bTempStop);
    stream.Exchange("m_fTempStopStartTime", m_fTempStopStartTime);
    stream.Exchange("m_fDefaultSpd", m_fDefaultSpd);
    stream.Exchange("m_fDefaultTurnSpd", m_fDefaultTurnSpd);
    stream.Exchange("m_fDefaultAcc", m_fDefaultAcc);
    stream.Exchange("m_fDefaultDecc", m_fDefaultDecc);
    BaseMover::LoadSave(stream, bSaving);
}

// 0x00265b24: PathMover::FrameUpdate (100 bytes)
void PathMover::FrameUpdate() {
    BaseMover::FrameUpdate();
    if (m_eMoveState != eNoDestRequested) {
        UpdateDistToDest();
        CheckForStop();
        UpdatePosition();
        UpdateSpeed();
        UpdateTurnState();
    }
}

// 0x00265b88: PathMover::MoveTo (292 bytes)
void PathMover::MoveTo(const V3 &vPos, bool bStopAtDest) {
    Vehicle()->MoveModel()->MoveWithPath(true);
    const V3 &vStartPos = PathFinder()->Pos();
    PathFinder()->StartNewPath(vStartPos, vPos);
    m_bStopAtDest = bStopAtDest;
    m_eMoveState = eMovingToDest;
    m_bTempStop = false;
    m_bReachedDest = false;
    if (PathFinder()->Turning()) {
        m_eTurnState = eTurning;
    } else {
        m_eTurnState = eStrait;
    }
    if (m_eTurnState == eTurning) {
        m_Audio.PlaySound_Skid();
    }
    if (m_fSpd < 0.0001220703125f) {
        SetTargetSpeed(m_fDefaultSpd, m_fDefaultAcc);
    }
    UpdateDistToDest();
    CheckForStop();
    UpdatePosition();
}

// 0x00265cac: PathMover::SetMoveParams (20 bytes)
void PathMover::SetMoveParams(float fDefaultSpd, float fDefaultTurnSpd, float fDefaultAcc, float fDefaultDecc) {
    m_fDefaultSpd = fDefaultSpd;
    m_fDefaultTurnSpd = fDefaultTurnSpd;
    m_fDefaultAcc = fDefaultAcc;
    m_fDefaultDecc = fDefaultDecc;
}

// 0x00265cc0: PathMover::Stop (28 bytes)
// A plain stop is a temporary stop; TempStop owns the state and timer update.
// The debug record places an unused V3 vNewDestPos at 0x0(sp). It is retained
// because it accounts for the original 0x20-byte frame and the ordinary call
// instead of the tail call the compiler would otherwise make.
void PathMover::Stop(float fStopDist) {
    V3 vNewDestPos;
    TempStop(fStopDist);
}

// 0x00265cdc: PathMover::TempStop (176 bytes)
void PathMover::TempStop(float fStopDist) {
    const float fStopAcc = CalcAcceleration(fStopDist, 0.0f);
    if (m_bTempStop && fStopAcc < ZAbs(m_fAcc)) {
        return;
    }
    SetTargetSpeed(0.0f, fStopAcc);
    if (!m_bTempStop) {
        m_fTempStopStartTime = g_pSysInterface->FrameTime;
    }
    m_bTempStop = true;
    m_Audio.PlaySound_Stop();
}

// 0x00265d8c: PathMover::Continue_ (60 bytes)
void PathMover::Continue_() {
    SetTargetSpeed(m_fDefaultSpd, m_fDefaultAcc);
    m_bTempStop = false;
    m_eMoveState = eMovingToDest;
    m_Audio.PlaySound_Running();
}

// 0x00265dc8: PathMover::SetTargetSpeedMultiplier (44 bytes)
void PathMover::SetTargetSpeedMultiplier(float fTargetSpdMultiplier, float fAccMultiplier) {
    SetTargetSpeed(m_fDefaultSpd * fTargetSpdMultiplier, m_fDefaultAcc * fAccMultiplier);
}

// 0x00265df4: PathMover::UpdateDistToDest (224 bytes)
void PathMover::UpdateDistToDest() {
    m_fDistToDest = m_pPathFinder->DistToDest();
    if (m_fDistToDest <= 15.0f) {
        m_eMoveState = eNoDestRequested;
        m_bReachedDest = true;
        if (m_bStopAtDest) {
            m_fSpd = 0.0f;
            m_fAcc = 0.0f;
        }
        Vehicle()->SendCommand(Vehicle(), m_msgPathFinished, 0);
    } else {
        m_bReachedDest = false;
    }
    if (m_fDistToDest >= 5.0f && m_eMoveState == eStoppingAtDest && m_fSpd <= 0.0001220703125f) {
        Continue_();
    }
}

// 0x00265ed4: PathMover::CheckForStop (256 bytes)
void PathMover::CheckForStop() {
    if (m_bStopAtDest && m_eMoveState == eMovingToDest) {
        const float fCurStopDist = CalcDistance(m_fDefaultDecc, 0.0f);
        if (m_fDistToDest <= fCurStopDist) {
            float fAccel = CalcAcceleration(m_fDistToDest + 10.0f, 0.0f);
            SetTargetSpeed(0.0f, fAccel);
            m_eMoveState = eStoppingAtDest;
            m_Audio.PlaySound_Stop();
        }
    } else if (m_bStopAtDest && m_eMoveState == eStoppingAtDest) {
        float fAccel = CalcAcceleration(m_fDistToDest + 10.0f, 0.0f);
        SetTargetSpeed(0.0f, fAccel);
    }
}

// 0x00265fd4: PathMover::UpdateSpeed (196 bytes)
void PathMover::UpdateSpeed() {
    if (g_pSysInterface->m_pSoundDll && ZAbs(m_fSpd) < 0.0001220703125f && m_fAcc != 0.0f) {
        m_Audio.PlaySound_Start();
    }
    m_fSpd += m_fAcc * g_pSysInterface->DeltaFrameTime;
    if (m_fAcc > 0.0f) {
        if (m_fTargetSpd < m_fSpd) {
            m_fSpd = m_fTargetSpd;
            m_fAcc = 0.0f;
        }
    } else if (m_fAcc < 0.0f) {
        if (m_fSpd < m_fTargetSpd) {
            m_fSpd = m_fTargetSpd;
            m_fAcc = 0.0f;
        }
    }
}

// 0x00266098: PathMover::UpdatePosition (124 bytes)
void PathMover::UpdatePosition() {
    float fDist = m_fSpd * g_pSysInterface->DeltaFrameTime;
    m_pPathFinder->NextPos(m_pPathFinder->TotalPathLength() == 0.0f ? 0.0f : fDist);
}

// 0x00266114: PathMover::UpdateTurnState (300 bytes)
void PathMover::UpdateTurnState() {
    if (m_eMoveState == eMovingToDest) {
        switch (m_eTurnState) {
        case eStrait:
            if (TurnAhead()) {
                m_eTurnState = eTurnDetected;
            }
            break;
        case eTurnDetected:
            if (m_fSpd > m_fDefaultTurnSpd) {
                SetTargetSpeed(m_fDefaultTurnSpd, m_fDefaultDecc);
            }
            m_eTurnState = eMovingToTurn;
            break;
        case eMovingToTurn:
            if (PathFinder()->Turning()) {
                m_eTurnState = eTurning;
            }
            break;
        case eTurning:
            if (!PathFinder()->Turning()) {
                m_eTurnState = eTurnDone;
            } else {
                m_Audio.PlaySound_Skid();
            }
            break;
        case eTurnDone:
            if (m_fSpd < m_fDefaultSpd) {
                SetTargetSpeed(m_fDefaultSpd, m_fDefaultAcc);
            }
            m_eTurnState = eStrait;
            break;
        }
    }
}

// 0x00266240: PathMover::TurnAhead (168 bytes)
const bool PathMover::TurnAhead() const {
    float fLookAheadDist = CalcDistance(m_fDefaultAcc, m_fDefaultTurnSpd) * 3.0f;
    V3 vAheadDir;
    PathFinder()->GetPathDir(vAheadDir, fLookAheadDist);
    if (vangle(PathFinder()->Dir(), vAheadDir) > 0.0872664526104927f) {
        return true;
    }
    return false;
}

// 0x002662e8: PathMover::SetTargetSpeed (40 bytes)
void PathMover::SetTargetSpeed(float fTargetSpd, float fAcc) {
    m_fAcc = ZAbs(fAcc);
    m_fTargetSpd = fTargetSpd;
    if (fTargetSpd < m_fSpd) {
        m_fAcc = -ZAbs(fAcc);
    }
}

// 0x00266310: PathMover::CalcDistance (60 bytes)
const float PathMover::CalcDistance(float fPosAcc, float fEndSpd) const {
    if (fPosAcc == 0.0f) {
        return 0.0f;
    }
    float fSpdChange = fEndSpd - m_fSpd;
    return fSpdChange * fSpdChange / fPosAcc * 0.5f;
}

// 0x0026634c: PathMover::CalcAcceleration (80 bytes)
const float PathMover::CalcAcceleration(float fDist, float fEndSpd) const {
    float fSpdChange = fEndSpd - m_fSpd;
    float fAcc = 1.0e38f;
    if (fDist > 0.0001220703125f) {
        fAcc = fSpdChange * fSpdChange / fDist * 0.5f;
    }
    return fAcc;
}

// 0x00452f58: PathMover::InitPos (72 bytes)
void PathMover::InitPos(const V3 &vCurPos) {
    PathFinder()->InitPos(vCurPos);
}

// 0x00452fa0: PathMover::SetSpline (40 bytes)
void PathMover::SetSpline(ZSHAPE *pSpline) {
    m_pPathFinder->SetSpline(pSpline);
}

// 0x00452fc8: PathMover::Pos (12 bytes)
const V3 &PathMover::Pos() const {
    return m_pPathFinder->Pos();
}

// 0x00452fd4: PathMover::Dir (12 bytes)
const V3 &PathMover::Dir() const {
    return m_pPathFinder->Dir();
}

// 0x00452fe0: PathMover::Spd (8 bytes)
const float PathMover::Spd() const {
    return m_fSpd;
}

// 0x00452fe8: PathMover::Acc (8 bytes)
const float PathMover::Acc() const {
    return m_fAcc;
}

// 0x00452ff0: PathMover::DirFactor (12 bytes)
const float PathMover::DirFactor() const {
    return m_pPathFinder->DirFactor();
}

// 0x00452ffc: PathMover::PathFinder (8 bytes)
PathFinderIF *PathMover::PathFinder() const {
    return m_pPathFinder;
}

// 0x00453004: PathMover::PathFinder (8 bytes)
void PathMover::PathFinder(PathFinderIF *pPathFinder) { m_pPathFinder = pPathFinder; }

