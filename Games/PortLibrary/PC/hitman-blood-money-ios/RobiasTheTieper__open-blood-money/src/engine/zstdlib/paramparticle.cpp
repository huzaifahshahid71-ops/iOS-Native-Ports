#include "engine/enginedata/exchange_templates.h"
#include "engine/zstdlib/paramparticle.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"

extern "C" float expf(float);

template <> void ISerializerStream::Exchange<V3>(const char *name, V3 &data);

// 0x00116ae4: ZParamParticle::LoadSave (144 bytes)
void ZParamParticle::LoadSave(ISerializerStream &stream) {
    stream.Exchange("m_vScaledGrav", m_vScaledGrav);
    stream.Exchange("m_fDrag", m_fDrag);
    stream.Exchange("m_vC1", m_vC1);
    stream.Exchange("m_vC2", m_vC2);
    stream.Exchange("m_fTime0", m_fTime0);
}

// 0x00116b74: ZParamParticle::Init (376 bytes)
void ZParamParticle::Init(const float *vPos0, const float *vVel0, const float *vGrav, float fDrag, float fTime0) {
    m_fDrag = fDrag;
    m_fTime0 = fTime0;
    if (fDrag < 0)
        m_fDrag = 0;
    if (m_fDrag >= 0.001f) {
        float fInvDrag = 1.0f / m_fDrag;
        vscalar(m_vScaledGrav, vGrav, fInvDrag);
        vsub(m_vC2, m_vScaledGrav, vVel0);
        vscalar(m_vC2, fInvDrag);
        vsub(m_vC1, vPos0, m_vC2);
    } else {
        vcopy(m_vC2, vVel0);
        vcopy(m_vC1, vPos0);
        vscalar(m_vScaledGrav, vGrav, 0.5f);
    }
}

// 0x00116cec: ZParamParticle::GetPos (172 bytes)
void ZParamParticle::GetPos(float *vPos, float fTime) const {
    fTime -= m_fTime0;
    if (m_fDrag >= 0.001f) {
        vaddscalar(vPos, m_vC1, m_vC2, expf(-m_fDrag * fTime));
        vaddscalar(vPos, m_vScaledGrav, fTime);
    } else {
        vaddscalar(vPos, m_vC1, m_vC2, fTime);
        vaddscalar(vPos, m_vScaledGrav, fTime * fTime);
    }
}

// 0x00116d98: ZParamParticle::GetVel (148 bytes)
void ZParamParticle::GetVel(float *vVel, float fTime) const {
    fTime -= m_fTime0;
    if (m_fDrag >= 0.001f) {
        float negativeDrag = -m_fDrag;
        vaddscalar(vVel, m_vScaledGrav, m_vC2, negativeDrag * expf(negativeDrag * fTime));
    } else {
        vaddscalar(vVel, m_vC2, m_vScaledGrav, fTime + fTime);
    }
}

// 0x00116e2c: ZParamParticle::GetPosVel (264 bytes)
void ZParamParticle::GetPosVel(float *vPos, float *vVel, float fTime) const {
    fTime -= m_fTime0;
    if (m_fDrag >= 0.001f) {
        float fExp = expf(-m_fDrag * fTime);
        vaddscalar(vPos, m_vC1, m_vC2, fExp);
        vaddscalar(vPos, m_vScaledGrav, fTime);
        vaddscalar(vVel, m_vScaledGrav, m_vC2, -m_fDrag * fExp);
    } else {
        vaddscalar(vPos, m_vC1, m_vC2, fTime);
        vaddscalar(vPos, m_vScaledGrav, fTime * fTime);
        vaddscalar(vVel, m_vC2, m_vScaledGrav, fTime + fTime);
    }
}

// 0x00439f30: ISerializerStream::Exchange<float [3]> (76 bytes)
template <> void ISerializerStream::Exchange<V3>(const char *name, V3 &data) {
    ZToken token;
    token = GetToken(name);
    ExchangeArray(token, data, 3);
}

// 0x00439f7c: ISerializerStream::Exchange<float> (72 bytes)
template void ISerializerStream::Exchange<float>(const char *, float &);

// 0x00439fc4: ISerializerStream::ExchangeArray<float> (164 bytes)
template void ISerializerStream::ExchangeArray<float>(ZToken, float *, uint32);

// 0x0043a068: ISerializerStream::Exchange<float> (100 bytes)
template void ISerializerStream::Exchange<float>(ZToken, float &);

