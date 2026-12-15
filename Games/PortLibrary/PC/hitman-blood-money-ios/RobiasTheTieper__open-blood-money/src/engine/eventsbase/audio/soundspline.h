#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDSPLINE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDSPLINE_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZSNDOBJ;

class ZSoundSpline : public CBaseEvent<ZSNDOBJ> {
    friend struct cProperties;
public:
    ZSoundSpline();
    virtual ~ZSoundSpline();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void PostInit();
    void PostInit2();
    void FrameUpdate();
    void CreateSourceList();
    void SetSplineVolume(float fVolume, float fPan);
    float StereoHeadModel(float fLeftEarAngle);
private:
    float m_fMinDist; // 0x30
    float m_fLogFactor0; // 0x34
    bool m_bSetVolume; // 0x38
    unsigned char unknown_039[0x3];
    float m_fVolume; // 0x3c
    float m_fPan; // 0x40
    float m_vBFormat[4];
    V3 *m_pSourceList; // 0x54
    uint32 m_lSources; // 0x58
    REFTAB m_PathSet; // 0x5c
    float m_fSourceLength; // 0x78
    float m_fRolloffFactor; // 0x7c
    float m_fPanFactor; // 0x80
    float m_fMaxDist; // 0x84
};

typedef char check_zsoundspline_size[(sizeof(void *) != 4 || (sizeof(ZSoundSpline) == 0x88)) ? 1 : -1];

#endif
