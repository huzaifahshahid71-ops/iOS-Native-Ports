#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_DISCOMOVE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_DISCOMOVE_H

#include "engine/geomsbase/cbaseevent.h"

class ZGEOM;

class ZDiscoMove : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    static ZPropertyInfo Info;
    virtual ~ZDiscoMove();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void GetXSpeed1(float &v);
    void SetXSpeed1(const float &v);
    void GetXSpeed2(float &v);
    void SetXSpeed2(const float &v);
    void GetYSpeed1(float &v);
    void SetYSpeed1(const float &v);
    void GetYSpeed2(float &v);
    void SetYSpeed2(const float &v);
    void GetZSpeed1(float &v);
    void SetZSpeed1(const float &v);
    void GetZSpeed2(float &v);
    void SetZSpeed2(const float &v);
    void GetXMax(float &v);
    void SetXMax(const float &v);
    void GetYMax(float &v);
    void SetYMax(const float &v);
    void GetZMax(float &v);
    void SetZMax(const float &v);
private:
    V3 m_vXSinPos; // 0x30
    V3 m_vYSinPos; // 0x3c
    V3 m_vZSinPos; // 0x48
    V3 m_vXSinSpeed; // 0x54
    V3 m_vYSinSpeed; // 0x60
    V3 m_vZSinSpeed; // 0x6c
    V3 m_vMax; // 0x78
    V3 m_vLastPos; // 0x84
    V3 m_vOrgPos; // 0x90
    bool m_bHeadZ; // 0x9c
    unsigned char unknown_09d[0x3];
    REF m_rTrackTo; // 0xa0
};

typedef char check_zdiscomove_size[(sizeof(void *) != 4 || (sizeof(ZDiscoMove) == 0xa4)) ? 1 : -1];

#endif
