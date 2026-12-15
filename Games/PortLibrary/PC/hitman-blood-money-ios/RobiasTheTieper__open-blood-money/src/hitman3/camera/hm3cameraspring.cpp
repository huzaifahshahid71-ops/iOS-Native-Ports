#include "hitman3/camera/hm3cameraspring.h"
#include "engine/system/sysinterface.h"

// 0x0030d8f4: ZHM3CameraSpring::ZHM3CameraSpring (76 bytes)
ZHM3CameraSpring::ZHM3CameraSpring() {
    m_fCurLen = 0.0f;
    m_fPreLen = 0.0f;
    m_fK = 0.01f;
    m_fRestLen = 0.0f;
    m_fSpd = 0.0f;
    m_fD = 0.0f;
    float *vPos = m_vPos;
    vPos[0] = vPos[1] = vPos[2] = m_fCurLen;
}

// 0x0030d940: ZHM3CameraSpring::Activate (40 bytes)
void ZHM3CameraSpring::Activate() {
    m_ttLastUpdate = g_pSysInterface->FrameTime;
}

// 0x0030d968: ZHM3CameraSpring::Update (212 bytes)
void ZHM3CameraSpring::Update(V3 &p0) {
    float fTimeStep = g_pSysInterface->FrameTime - m_ttLastUpdate;
    if (fTimeStep < 0.0001220703125f) {
        return;
    }
    ApplyForce(p0, m_vPos, fTimeStep);
    m_ttLastUpdate = g_pSysInterface->FrameTime;
    vcopy(p0, m_vPos);
}

// 0x0030da3c: ZHM3CameraSpring::ApplyForce (304 bytes)
void ZHM3CameraSpring::ApplyForce(V3 &p0, V3 &p1, float fTimeStep) {
    V3 vSpring;
    V3 vDiff;
    vsub(vSpring, p0, p1);
    m_fCurLen = vlen(vSpring);
    if (m_fCurLen < 0.0001220703125f) {
        return;
    }
    float fK = m_fK * (m_fCurLen - m_fRestLen) + m_fD * m_fSpd;
    vcopy(vDiff, vSpring);
    float F = -fK / m_fCurLen;
    vscalar(vSpring, F);
    vneg(vSpring);
    vadd(p1, p1, vSpring);
    m_fSpd = (m_fCurLen - m_fPreLen) / fTimeStep;
    m_fPreLen = m_fCurLen;
}

// 0x00462054: ZHM3CameraSpring::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraSpring::GetProperties() const {
    return Info;
}

// 0x00462060: ZHM3CameraSpring::LoadObject (20 bytes)
void ZHM3CameraSpring::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
}

// 0x00462074: ZHM3CameraSpring::SaveObject (20 bytes)
void ZHM3CameraSpring::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
}

