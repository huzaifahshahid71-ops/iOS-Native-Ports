#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERASPRING_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERASPRING_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/rtp.h"
#include "engine/fysix/fysix_vector.h"

class ZHM3CameraSpring : public RTP::cBase {
    friend struct cProperties;
public:
    ZHM3CameraSpring();
    virtual ~ZHM3CameraSpring() {}
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    void Activate();
    void Update(V3 &p0);
    void ApplyForce(V3 &p0, V3 &p1, float fTimeStep);
    void SetPos(V3 &vPos) { vcopy(m_vPos, vPos); }
    V3 &GetPos() { return m_vPos; }
    void SetSpringConstants(float fK, float fD) {
        m_fD = fD;
        m_fK = fK;
    }
    static ZPropertyInfo Info;

private:
    float m_fCurLen;                             // 0x04
    float m_fRestLen;                            // 0x08
    float m_fPreLen;                             // 0x0c
    float m_fSpd;                                // 0x10
    float m_fK;                                  // 0x14
    float m_fD;                                  // 0x18
    TIMETYPE m_ttLastUpdate;                     // 0x1c
    V3 m_vPos;                                   // 0x20
};

typedef char check_zhm3cameraspring_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraSpring) == 0x2c)) ? 1 : -1];

#endif
