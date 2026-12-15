#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERACOLI_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERACOLI_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/rtp.h"
#include "engine/system/minmaxoperator.h"

class ZBaseGeom;

struct SCameraCollision {
    V3 lp;
    V3 ln;
    V3 cp;
    float t;
    ZBaseGeom *pBaseGeom;
    float fLength;
    bool bColi;
};

class ZHM3CameraColi : public RTP::cBase {
    friend struct cProperties;
public:
    ZHM3CameraColi();
    virtual ~ZHM3CameraColi() {}
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    float GetColiLength() const { return ZMAX(m_fColiLength - m_fDistWall, 0.0f); }
    bool CheckColi(float *vFrom, float *vTo);
    void CalcCollisionParameters(float *vFrom, float *vTo);
    void UpdateColiLengthTimed();
    float GetColiLengthTimed() const;
    void ForceResetColiLengthTimed();
    static ZPropertyInfo Info;

private:
    SCameraCollision m_ColiInfo[5];              // 0x004
    float m_fColiLength;                         // 0x108
    bool m_bColi;                                // 0x10c
    float m_fDistWall;                           // 0x110
    int32 m_iCurColi;                            // 0x114
    int32 m_iClosestColi;                        // 0x118
    float m_fColiLengthTimed;                    // 0x11c
    TIMETYPE m_fColiLengthTime;                  // 0x120
};

typedef char check_zhm3cameracoli_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraColi) == 0x124)) ? 1 : -1];

#endif
