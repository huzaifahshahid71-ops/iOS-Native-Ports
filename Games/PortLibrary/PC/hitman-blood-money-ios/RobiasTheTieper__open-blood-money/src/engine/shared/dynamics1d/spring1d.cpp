#include "engine/shared/dynamics1d/spring1d.h"
#include "engine/shared/dynamics1d/particle1d.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/abs.h"

// 0x0025ffa8: CSpring1D::CSpring1D (68 bytes)
CSpring1D::CSpring1D() {
    m_fCurLen = 0.0f;
    m_fPreLen = 0.0f;
    m_fCurSpd = 0.0f;
    m_fK = 0.0f;
    m_fD = 0.0f;
    m_fRestLen = 0.0f;
    m_pP1 = 0;
    m_pP2 = 0;
    SetParamsHeavyCar(0.0f);
}

// 0x0025ffec: CSpring1D::LoadSave (248 bytes)
void CSpring1D::LoadSave(ISerializerStream &stream, const bool bSaving) {
    stream.Exchange("m_fCurLen", m_fCurLen);
    stream.Exchange("m_fPreLen", m_fPreLen);
    stream.Exchange("m_fCurSpd", m_fCurSpd);
    stream.Exchange("m_fK", m_fK);
    stream.Exchange("m_fD", m_fD);
    stream.Exchange("m_fRestLen", m_fRestLen);
    if (m_pP1) {
        m_pP1->LoadSave(stream, bSaving);
    }
    if (m_pP2) {
        m_pP2->LoadSave(stream, bSaving);
    }
}

// 0x002600e4: CSpring1D::SetParamsHeavyCar (72 bytes)
void CSpring1D::SetParamsHeavyCar(float fDamperLen) {
    if (fDamperLen == 0.0f)
        fDamperLen = 80.0f;
    SetParams(25000.0f, 2000.0f, fDamperLen);
}

// 0x0026012c: CSpring1D::ApplyForce (232 bytes)
float CSpring1D::ApplyForce(float fTimeStep) {
    m_fCurLen = GetLen();
    if (m_fCurLen == 0.0f)
        return 0.0f;
    float fExtension = m_fCurLen - m_fRestLen;
    float F = -m_fK * fExtension - m_fD * m_fCurSpd;
    float fForceDir = 1.0f;
    if (m_pP1->m_fPos - m_pP2->m_fPos < 0.0f)
        fForceDir = -1.0f;
    m_pP1->m_fForce += F * fForceDir;
    m_pP2->m_fForce += -F * fForceDir;
    float fDeltaLen = m_fCurLen - m_fPreLen;
    m_fCurSpd = fDeltaLen / fTimeStep;
    m_fPreLen = m_fCurLen;
    return F;
}

// 0x00260214: CSpring1D::Reset (48 bytes)
void CSpring1D::Reset() {
    float length = GetLen();
    m_fCurLen = length;
    m_fPreLen = length;
    m_fCurSpd = 0.0f;
}

// 0x00260244: CSpring1D::SetParams (32 bytes)
void CSpring1D::SetParams(float fK, float fDamping, float fRestLen) {
    m_fK = fK;
    m_fD = fDamping;
    SetRestLen(fRestLen);
}

// 0x00260264: CSpring1D::SetRestLen (40 bytes)
void CSpring1D::SetRestLen(float fRestLen) {
    if (fRestLen == 0.0f)
        m_fRestLen = 0.1f;
    else
        m_fRestLen = fRestLen;
}

// 0x0026028c: CSpring1D::GetLen (32 bytes)
float CSpring1D::GetLen() {
    return ZAbs(m_pP1->m_fPos - m_pP2->m_fPos);
}

// 0x002602ac: CSpring1D::SetParticles (28 bytes)
void CSpring1D::SetParticles(CParticle1D *pP1, CParticle1D *pP2) {
    m_pP1 = pP1;
    m_pP2 = pP2;
    Reset();
}

