#include "engine/shared/dynamics1d/particle1d.h"
#include "engine/serializerlib/serializerstream.h"

// 0x0025fd4c: CParticle1D::CParticle1D (40 bytes)
CParticle1D::CParticle1D() {
    m_fPos = 0;
    m_fPrePos = 0;
    m_fForce = 0;
    m_fMinPos = -1.0e38f;
}

// 0x0025fd74: CParticle1D::LoadSave (144 bytes)
void CParticle1D::LoadSave(ISerializerStream &stream, const bool) {
    stream.Exchange("m_fPos", m_fPos);
    stream.Exchange("m_fPrePos", m_fPrePos);
    stream.Exchange("m_fForce", m_fForce);
    stream.Exchange("m_fMinPos", m_fMinPos);
    stream.Exchange("m_fInvMass", m_fInvMass);
}

// 0x0025fe04: CParticle1D::SetParamsHeavyCar (8 bytes)
void CParticle1D::SetParamsHeavyCar() {
}

// 0x0025fe0c: CParticle1D::InitPos (16 bytes)
void CParticle1D::InitPos(float fPos) {
    m_fPos = fPos;
    m_fPrePos = fPos;
    m_fForce = 0.0f;
}

// 0x0025fe1c: CParticle1D::InitGroundPos (8 bytes)
void CParticle1D::InitGroundPos(float fMinPos) {
    m_fMinPos = fMinPos;
}

// 0x0025fe24: CParticle1D::SetGroundAndHorSpeed (28 bytes)
void CParticle1D::SetGroundAndHorSpeed(float fMinPos, float fHorSpd) {
    if (fMinPos != -1.0e38f)
        m_fMinPos = fMinPos;
}

// 0x0025fe40: CParticle1D::VerletG (168 bytes)
void CParticle1D::VerletG(float fDeltaTime) {
    float pos = m_fPos;
    float newPos = pos + pos - m_fPrePos + m_fForce * m_fInvMass * (fDeltaTime * fDeltaTime);
    float delta = newPos - pos;
    if (delta > 1.5f)
        newPos = pos + 1.5f;
    else if (delta < -1.5f)
        newPos = pos - 1.5f;
    m_fPos = newPos;
    m_fPrePos = pos;
    float penetration = m_fMinPos - newPos;
    if (penetration >= 0.0001220703125f) {
        m_fPos = m_fMinPos;
        m_fPrePos = pos + penetration * 0.5f;
    }
}

// 0x0025fee8: CParticle1D::AtMinPos (48 bytes)
bool CParticle1D::AtMinPos() {
    return m_fPos <= m_fMinPos + 0.1f;
}

// 0x0025ff18: CParticle1D::SetMass (76 bytes)
void CParticle1D::SetMass(float fMass) {
    if (fMass == 1.0e38f)
        m_fInvMass = 0.0f;
    else if (fMass == 0.0f)
        m_fInvMass = 1.0e38f;
    else
        m_fInvMass = 1.0f / fMass;
}

// 0x0025ff64: CParticle1D::GetMass (60 bytes)
float CParticle1D::GetMass() {
    if (m_fInvMass > 0.0f)
        return 1.0f / m_fInvMass;
    return 1.0e38f;
}

// 0x0025ffa0: CParticle1D::GetGroundPos (8 bytes)
float CParticle1D::GetGroundPos() {
    return m_fMinPos;
}

